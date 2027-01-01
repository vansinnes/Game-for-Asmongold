#include "BlastMode.h"

#include "Components/AudioComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "ImageUtils.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Modules/ModuleManager.h"
#include "Sound/SoundWaveProcedural.h"
#include <cmath>
#include "Paint.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, GoGoNinjaBlast, "GoGoNinjaBlast");

struct FBlastSession
{
    blast::Run Game;
    TArray<uint8> Music, Effects;
    int32 MusicCursor = 0;
    int32 Voices[blast::Count] = {};
    bool bStarted = false;

    void Mix(USoundWaveProcedural *Stream)
    {
        constexpr int32 Size = 16000;
        if (!Stream || Music.Num() < 2 || Effects.Num() < blast::Count * Size * 2)
            return;
        if (Game.mode == blast::Running)
            bStarted = true;
        for (int32 i = 0; i < blast::Count; ++i)
        {
            if (Game.sounds & (1 << i))
                Voices[i] = Size;
        }
        Game.sounds = 0;
        const int16 *Track = reinterpret_cast<const int16 *>(Music.GetData());
        const int16 *Clips = reinterpret_cast<const int16 *>(Effects.GetData());
        int16 Output[2048];
        const int32 Needed = 2048 - Stream->GetAvailableAudioByteCount() / 2;
        if (Needed <= 0)
            return;
        for (int32 n = 0; n < Needed; ++n)
        {
            int32 Sample = 0;
            if (bStarted)
            {
                Sample = Track[MusicCursor] * 38 / 100;
                MusicCursor = (MusicCursor + 1) % (Music.Num() / 2);
            }
            for (int32 i = 0; i < blast::Count; ++i)
            {
                if (Voices[i] > 0)
                    Sample += Clips[(i + 1) * Size - Voices[i]--];
            }
            Output[n] = Game.muted ? 0 : static_cast<int16>(FMath::Clamp(Sample, -32768, 32767));
        }
        Stream->QueueAudio(reinterpret_cast<const uint8 *>(Output), Needed * 2);
    }
};

ABlastMode::ABlastMode()
{
    DefaultPawnClass = nullptr;
    HUDClass = ABlastHUD::StaticClass();
}

void ABlastHUD::BeginPlay()
{
    Super::BeginPlay();
    Session = MakeShared<FBlastSession>();
    const FString Root = FPaths::ProjectContentDir() / TEXT("Arcade");
    for (const TCHAR *Name : {TEXT("Sprites.png"), TEXT("Title.png"), TEXT("Worlds.png")})
    {
        TArray<uint8> Bytes;
        FFileHelper::LoadFileToArray(Bytes, *(Root / Name));
        UTexture2D *Art = Bytes.IsEmpty() ? nullptr : FImageUtils::ImportBufferAsTexture2D(Bytes);
        if (!Art)
        {
            UE_LOG(LogTemp, Error, TEXT("GoGo Ninja Blast! Failed to load %s"), Name);
            Session.Reset();
            return;
        }
        Textures.Add(Art);
        Art->Filter = TF_Nearest;
        Art->NeverStream = true;
        Art->UpdateResource();
    }

    FFileHelper::LoadFileToArray(Session->Music, *(Root / TEXT("Chase.pcm")));
    FFileHelper::LoadFileToArray(Session->Effects, *(Root / TEXT("Effects.pcm")));
    Stream = NewObject<USoundWaveProcedural>(this);
    Stream->SetSampleRate(32000);
    Stream->NumChannels = 1;
    Stream->Duration = INDEFINITELY_LOOPING_DURATION;
    Stream->bLooping = false;
    Session->Mix(Stream);
    Speaker = UGameplayStatics::SpawnSound2D(this, Stream);

    FInputModeGameAndUI Input;
    Input.SetHideCursorDuringCapture(false);
    Input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    PlayerOwner->SetInputMode(Input);
    PlayerOwner->bShowMouseCursor = true;
}

void ABlastHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !Session || !PlayerOwner || Canvas->SizeX < 1 || Canvas->SizeY < 1)
        return;
    auto &Game = Session->Game;
    const float ScaleFactor = FMath::Min(Canvas->SizeX / 640.f, Canvas->SizeY / 360.f);
    const float X0 = (Canvas->SizeX - ScaleFactor * 640.f) / 2;
    const float Y0 = (Canvas->SizeY - ScaleFactor * 360.f) / 2;
    float MouseX, MouseY;
    if (!PlayerOwner->GetMousePosition(MouseX, MouseY))
    {
        MouseX = X0 + Game.mx * ScaleFactor;
        MouseY = Y0 + Game.my * ScaleFactor;
    }

    int32 HeldKeys = 0, Presses = 0;
    auto ReadKey = [&](const FKey &Key, int32 Bits) {
        if (PlayerOwner->IsInputKeyDown(Key))
            HeldKeys |= Bits;
        if (PlayerOwner->WasInputKeyJustPressed(Key))
            Presses |= Bits;
    };
    ReadKey(EKeys::A, blast::Left);
    ReadKey(EKeys::Left, blast::Left);
    ReadKey(EKeys::D, blast::Right);
    ReadKey(EKeys::Right, blast::Right);
    ReadKey(EKeys::W, blast::Jump);
    ReadKey(EKeys::SpaceBar, blast::Jump);
    ReadKey(EKeys::Up, blast::Up | blast::Jump);
    ReadKey(EKeys::Down, blast::Down);
    ReadKey(EKeys::LeftMouseButton, blast::Cut);
    ReadKey(EKeys::LeftShift, blast::Dodge);
    ReadKey(EKeys::RightShift, blast::Dodge);
    ReadKey(EKeys::Enter, blast::Confirm);
    ReadKey(EKeys::Escape, blast::Back);
    ReadKey(EKeys::P, blast::Back);
    ReadKey(EKeys::H, blast::Help);
    ReadKey(EKeys::M, blast::Mute);
    ReadKey(EKeys::R, blast::Restart);
    ReadKey(EKeys::F, blast::Full);
    Presses |= HeldKeys & ~Game.held;
    Game.update(GetWorld()->GetDeltaSeconds(), HeldKeys, Presses, (MouseX - X0) / ScaleFactor,
                (MouseY - Y0) / ScaleFactor);
    Game.render();
    Session->Mix(Stream);
    if (Game.fullscreen)
    {
        Game.fullscreen = false;
        PlayerOwner->ConsoleCommand(TEXT("fullscreen"), false);
    }
    PlayerOwner->CurrentMouseCursor =
        Game.mode == blast::Running ? EMouseCursor::None : EMouseCursor::Default;

    for (int32 i = 0; i < Game.count; ++i)
    {
        const auto &Q = Game.list[i];
        UTexture2D *Tex = Textures[Q.sheet];
        const float TW = static_cast<float>(Tex->GetSizeX());
        const float TH = static_cast<float>(Tex->GetSizeY());
        FLinearColor Tint =
            FLinearColor::FromSRGBColor(FColor((Q.color >> 16) & 255, (Q.color >> 8) & 255, Q.color & 255));
        Tint.A = Q.alpha;
        const bool bFlip = Q.w < 0;
        DrawTexture(Tex, X0 + Q.x * ScaleFactor, Y0 + Q.y * ScaleFactor, FMath::Abs(Q.w) * ScaleFactor,
                    Q.h * ScaleFactor, (Q.tx + (bFlip ? Q.tw : 0)) / TW, Q.ty / TH,
                    (bFlip ? -Q.tw : Q.tw) / TW, Q.th / TH, Tint, BLEND_Translucent, 1.f, false,
                    FMath::RadiansToDegrees(Q.rotation), FVector2D(.5, .5));
    }
    // Hide any sprites extending into the letterbox bars.
    if (X0 > 0)
    {
        DrawRect(FLinearColor::Black, 0, 0, X0, Canvas->SizeY);
        DrawRect(FLinearColor::Black, Canvas->SizeX - X0, 0, X0, Canvas->SizeY);
    }
    if (Y0 > 0)
    {
        DrawRect(FLinearColor::Black, 0, 0, Canvas->SizeX, Y0);
        DrawRect(FLinearColor::Black, 0, Canvas->SizeY - Y0, Canvas->SizeX, Y0);
    }
}

void ABlastHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (Speaker)
        Speaker->Stop();
    Session.Reset();
    Super::EndPlay(EndPlayReason);
}
