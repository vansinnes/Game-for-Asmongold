#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define UNICODE
#include <cmath>
#include "Paint.h"
#include <windows.h>
#include <mmsystem.h>
#include <d3d9.h>
#include <initguid.h>
#include <wincodec.h>

namespace
{
constexpr wchar_t title[] = L"GoGo Ninja Blast!";
blast::Run game;
int held, pressed;
bool borderless, resizeNeeded;
WINDOWPLACEMENT previous{sizeof(WINDOWPLACEMENT)};
struct Asset
{
    BYTE *bytes;
    DWORD length;
    explicit Asset(int id)
    {
        HRSRC res = FindResourceW(nullptr, MAKEINTRESOURCEW(id), RT_RCDATA);
        length = SizeofResource(nullptr, res);
        bytes = static_cast<BYTE *>(LockResource(LoadResource(nullptr, res)));
    }
};

// WIC reads the PNGs directly from the executable. No working directory is required.
struct Sheet
{
    IDirect3DTexture9 *texture = nullptr;
    UINT width = 0, height = 0;
    bool load(IDirect3DDevice9 *device, IWICImagingFactory *factory, int id)
    {
        Asset asset(id);
        IWICStream *stream = nullptr;
        IWICBitmapDecoder *decoder = nullptr;
        IWICBitmapFrameDecode *frame = nullptr;
        IWICFormatConverter *bitmap = nullptr;
        D3DLOCKED_RECT pixels{};
        bool ok = asset.bytes && SUCCEEDED(factory->CreateStream(&stream)) &&
                  SUCCEEDED(stream->InitializeFromMemory(asset.bytes, asset.length)) &&
                  SUCCEEDED(factory->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnLoad,
                                                             &decoder)) &&
                  SUCCEEDED(decoder->GetFrame(0, &frame)) &&
                  SUCCEEDED(factory->CreateFormatConverter(&bitmap)) &&
                  SUCCEEDED(bitmap->Initialize(frame, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone,
                                               nullptr, 0, WICBitmapPaletteTypeCustom)) &&
                  SUCCEEDED(bitmap->GetSize(&width, &height)) &&
                  SUCCEEDED(device->CreateTexture(width, height, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED,
                                                  &texture, nullptr)) &&
                  SUCCEEDED(texture->LockRect(0, &pixels, nullptr, 0));
        if (ok)
        {
            ok = SUCCEEDED(bitmap->CopyPixels(nullptr, pixels.Pitch, pixels.Pitch * height,
                                              static_cast<BYTE *>(pixels.pBits)));
            texture->UnlockRect(0);
        }
        if (bitmap)
            bitmap->Release();
        if (frame)
            frame->Release();
        if (decoder)
            decoder->Release();
        if (stream)
            stream->Release();
        return ok;
    }
};

struct Vertex
{
    float x, y, z, rhw;
    DWORD tint;
    float u, v;
};
struct Display
{
    IDirect3D9 *api = nullptr;
    IDirect3DDevice9 *device = nullptr;
    D3DPRESENT_PARAMETERS params{};
    Sheet sheets[3];
    Vertex vertices[2400 * 6];
    float scale = 1, left = 0, top = 0;
    int batch = 0, used = 0;

    bool open(HWND window)
    {
        api = Direct3DCreate9(D3D_SDK_VERSION);
        params.Windowed = TRUE;
        params.SwapEffect = D3DSWAPEFFECT_DISCARD;
        params.BackBufferFormat = D3DFMT_UNKNOWN;
        params.hDeviceWindow = window;
        params.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
        if (!api || FAILED(api->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, window,
                                             D3DCREATE_SOFTWARE_VERTEXPROCESSING, &params, &device)))
            return false;
        IWICImagingFactory *factory = nullptr;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_IWICImagingFactory, reinterpret_cast<void **>(&factory))))
            return false;
        bool ok = true;
        for (int i = 0; i < 3; i++)
            ok = ok && sheets[i].load(device, factory, 101 + i);
        factory->Release();
        resizeNeeded = false;
        return ok;
    }

    bool ready(HWND window)
    {
        RECT client;
        GetClientRect(window, &client);
        if (!client.right || !client.bottom || IsIconic(window))
            return false;
        HRESULT state = device->TestCooperativeLevel();
        if (state == D3DERR_DEVICELOST)
            return false;
        if (resizeNeeded || state == D3DERR_DEVICENOTRESET)
        {
            params.BackBufferWidth = client.right;
            params.BackBufferHeight = client.bottom;
            params.BackBufferFormat = D3DFMT_UNKNOWN;
            if (FAILED(device->Reset(&params)))
                return false;
            resizeNeeded = false;
        }
        scale = blast::low(client.right / 640.f, client.bottom / 360.f);
        left = (client.right - scale * 640) / 2;
        top = (client.bottom - scale * 360) / 2;
        return true;
    }
    void flush()
    {
        if (!used)
            return;
        device->SetTexture(0, sheets[batch].texture);
        device->DrawPrimitiveUP(D3DPT_TRIANGLELIST, used / 3, vertices, sizeof(Vertex));
        used = 0;
    }
    void draw()
    {
        device->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
        device->Clear(0, nullptr, D3DCLEAR_TARGET, 0xff03051a, 1, 0);
        if (FAILED(device->BeginScene()))
            return;
        RECT clip{LONG(left), LONG(top), LONG(left + 640 * scale), LONG(top + 360 * scale)};
        device->SetScissorRect(&clip);
        device->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
        device->SetRenderState(D3DRS_LIGHTING, FALSE);
        device->SetRenderState(D3DRS_ZENABLE, FALSE);
        device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT);
        device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
        device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        for (int i = 0; i < game.count; ++i)
        {
            const auto &q = game.list[i];
            if (q.sheet != batch)
            {
                flush();
                batch = q.sheet;
            }
            auto &tex = sheets[batch];
            float w = blast::mag(q.w), h = q.h;
            float cx = left + (q.x + w * .5f) * scale - .5f, cy = top + (q.y + h * .5f) * scale - .5f;
            float cs = std::cos(q.rotation) * scale, sn = std::sin(q.rotation) * scale;
            DWORD color = (DWORD(blast::bound(q.alpha, 0, 1) * 255 + .5f) << 24) | DWORD(q.color);
            constexpr int order[] = {0, 1, 2, 2, 1, 3};
            for (int j : order)
            {
                int col = j & 1, row = j >> 1;
                float a = (col - .5f) * w, b = (row - .5f) * h;
                float u = (q.tx + (q.w < 0 ? 1 - col : col) * q.tw) / float(tex.width);
                float v = (q.ty + row * q.th) / float(tex.height);
                vertices[used++] = {cx + cs * a - sn * b, cy + sn * a + cs * b, 0, 1, color, u, v};
            }
        }
        flush();
        device->EndScene();
        device->Present(nullptr, nullptr, nullptr, nullptr);
    }
    void close()
    {
        for (auto &sheet : sheets)
            if (sheet.texture)
                sheet.texture->Release();
        if (device)
            device->Release();
        if (api)
            api->Release();
    }
} display;

struct Mixer
{
    static constexpr int frames = 512, blocks = 5, length = 16000;
    WAVEHDR headers[blocks]{};
    short samples[blocks][frames]{};
    int cursor = 0, active[blast::Count]{}, next = 0;
    HWAVEOUT output = nullptr;
    bool playing = false;
    const short *music = nullptr, *effects = nullptr;
    int duration = 0;
    void open()
    {
        Asset a(104), b(105);
        if (!a.bytes || !b.bytes || b.length < blast::Count * length * 2)
            return;
        music = reinterpret_cast<short *>(a.bytes);
        effects = reinterpret_cast<short *>(b.bytes);
        duration = a.length / 2;
        WAVEFORMATEX fmt{WAVE_FORMAT_PCM, 1, 32000, 64000, 2, 16, 0};
        if (waveOutOpen(&output, WAVE_MAPPER, &fmt, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR)
        {
            output = nullptr;
            return;
        }
        for (int i = 0; i < blocks; i++)
        {
            headers[i].lpData = reinterpret_cast<char *>(samples[i]);
            headers[i].dwBufferLength = sizeof(samples[i]);
            waveOutPrepareHeader(output, &headers[i], sizeof(WAVEHDR));
        }
    }
    void update(bool focused)
    {
        int cues = game.sounds;
        game.sounds = 0;
        if (!output)
            return;
        if (game.mode == blast::Running)
            playing = true;
        for (int i = 0; i < blast::Count; i++)
            if (cues & (1 << i))
                active[i] = length;
        for (int i = 0; i < blocks; i++)
        {
            WAVEHDR &hdr = headers[next];
            if (hdr.dwFlags & WHDR_INQUEUE)
                break;
            for (short &dest : samples[next])
            {
                int value = 0;
                if (playing && focused)
                {
                    value = music[cursor] * 38 / 100;
                    cursor = (cursor + 1) % duration;
                }
                for (int s = 0; s < blast::Count; s++)
                    if (active[s] > 0)
                        value += effects[(s + 1) * length - active[s]--];
                dest = game.muted || !focused ? 0 : short(blast::bound(float(value), -32768, 32767));
            }
            waveOutWrite(output, &hdr, sizeof(WAVEHDR));
            next = (next + 1) % blocks;
        }
    }
    void close()
    {
        if (!output)
            return;
        waveOutReset(output);
        for (auto &hdr : headers)
            waveOutUnprepareHeader(output, &hdr, sizeof(WAVEHDR));
        waveOutClose(output);
    }
} audio;

int keyFor(WPARAM code)
{
    switch (code)
    {
    case 'A':
    case VK_LEFT:
        return blast::Left;
    case 'D':
    case VK_RIGHT:
        return blast::Right;
    case 'W':
    case VK_SPACE:
        return blast::Jump;
    case VK_UP:
        return blast::Jump | blast::Up;
    case VK_DOWN:
        return blast::Down;
    case VK_SHIFT:
        return blast::Dodge;
    case VK_RETURN:
        return blast::Confirm;
    case VK_ESCAPE:
    case 'P':
        return blast::Back;
    case 'M':
        return blast::Mute;
    case 'H':
        return blast::Help;
    case 'R':
        return blast::Restart;
    case 'F':
    case VK_F11:
        return blast::Full;
    default:
        return 0;
    }
}

void toggle(HWND window)
{
    if (!borderless)
    {
        GetWindowPlacement(window, &previous);
        MONITORINFO info{sizeof(MONITORINFO)};
        GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &info);
        RECT r = info.rcMonitor;
        SetWindowLongPtrW(window, GWL_STYLE, WS_VISIBLE | WS_POPUP);
        SetWindowPos(window, HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_FRAMECHANGED);
    }
    else
    {
        SetWindowLongPtrW(window, GWL_STYLE, WS_VISIBLE | WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(window, &previous);
        SetWindowPos(window, nullptr, 0, 0, 0, 0, SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);
    }
    borderless = !borderless;
    resizeNeeded = true;
}

LRESULT CALLBACK events(HWND window, UINT message, WPARAM key, LPARAM data)
{
    switch (message)
    {
    case WM_KEYDOWN:
        held |= keyFor(key);
        if (!(data & (1L << 30)))
            pressed |= keyFor(key);
        return 0;
    case WM_KEYUP:
        held &= ~keyFor(key);
        return 0;
    case WM_LBUTTONDOWN:
        SetCapture(window);
        held |= blast::Cut;
        pressed |= blast::Cut;
        return 0;
    case WM_LBUTTONUP:
        held &= ~blast::Cut;
        ReleaseCapture();
        return 0;
    case WM_CAPTURECHANGED:
        held &= ~blast::Cut;
        return 0;
    case WM_KILLFOCUS:
        held = pressed = 0;
        if (game.mode == blast::Running)
            game.mode = blast::Paused;
        return 0;
    case WM_SETCURSOR:
        if (LOWORD(data) == HTCLIENT)
        {
            SetCursor(game.mode == blast::Running ? nullptr : LoadCursorW(nullptr, IDC_ARROW));
            return TRUE;
        }
        break;
    case WM_SIZE:
        resizeNeeded = true;
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, key, data);
}
} // namespace

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show)
{
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)))
        return 1;
    WNDCLASSW wc{};
    wc.hInstance = instance;
    wc.lpszClassName = L"GoGoNinjaBlast";
    wc.lpfnWndProc = events;
    wc.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(1));
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    RECT work{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    int w = work.right - work.left, h = work.bottom - work.top;
    float scale = blast::low(2.f, blast::low((w - 48) / 640.f, (h - 100) / 360.f));
    RECT r{0, 0, LONG(640 * scale), LONG(360 * scale)};
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    int width = r.right - r.left, height = r.bottom - r.top;
    HWND window =
        CreateWindowExW(0, wc.lpszClassName, title, WS_OVERLAPPEDWINDOW, work.left + (w - width) / 2,
                        work.top + (h - height) / 2, width, height, nullptr, nullptr, instance, nullptr);
    if (!window || !display.open(window))
    {
        MessageBoxW(nullptr,
                    L"Windows could not start the graphics device or load the artwork. Please check your "
                    L"graphics driver.",
                    title, MB_ICONERROR);
        display.close();
        CoUninitialize();
        return 1;
    }
    audio.open();
    ShowWindow(window, show);
    LARGE_INTEGER freq, last, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&last);
    MSG msg{};
    while (true)
    {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                break;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (msg.message == WM_QUIT)
            break;
        if (!display.ready(window))
        {
            Sleep(25);
            QueryPerformanceCounter(&last);
            continue;
        }
        QueryPerformanceCounter(&now);
        float seconds = float(double(now.QuadPart - last.QuadPart) / freq.QuadPart);
        last = now;
        POINT mouse{};
        GetCursorPos(&mouse);
        ScreenToClient(window, &mouse);
        blast::Mode before = game.mode;
        game.update(seconds, held, pressed, (mouse.x - display.left) / display.scale,
                    (mouse.y - display.top) / display.scale);
        pressed = 0;
        if (game.fullscreen)
        {
            game.fullscreen = false;
            toggle(window);
        }
        if (before != game.mode && GetForegroundWindow() == window)
        {
            SetCursor(game.mode == blast::Running ? nullptr : wc.hCursor);
        }
        audio.update(GetForegroundWindow() == window);
        game.render();
        display.draw();
    }
    audio.close();
    display.close();
    CoUninitialize();
    return 0;
}
