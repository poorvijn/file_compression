#include <windows.h>
#include <commdlg.h>
#include <stdio.h>
#include <string.h>

#define MAX_TREE_HT 256

void generateShannonFanoCodes(int start, int end, int freq[], unsigned char data[], char codes[256][MAX_TREE_HT]) {
    if (start >= end) return;
    int total = 0;
    for (int i = start; i <= end; i++) total += freq[data[i]];
    int half = total / 2, sum = 0, mid = start;
    for (int i = start; i <= end; i++) {
        sum += freq[data[i]];
        if (sum >= half) { mid = i; break; }
    }
    for (int i = start; i <= mid; i++) strcat(codes[data[i]], "0");
    for (int i = mid + 1; i <= end; i++) strcat(codes[data[i]], "1");
    if (start < mid) generateShannonFanoCodes(start, mid, freq, data, codes);
    if (mid + 1 < end) generateShannonFanoCodes(mid + 1, end, freq, data, codes);
}

void compressFile(const char* inputFile, const char* outputFile) {
    FILE *in = fopen(inputFile, "rb");
    if (!in) { MessageBox(NULL, "Cannot open input file", "Error", MB_OK); return; }

    int freq[256] = {0};
    unsigned char c;
    while (fread(&c, 1, 1, in)) freq[c]++;
    unsigned char data[256];
    int size = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i]) data[size++] = (unsigned char)i;
    }

    if (size == 0) {
        MessageBox(NULL, "File is empty!", "Error", MB_OK);
        fclose(in);
        return;
    }
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (freq[data[i]] < freq[data[j]]) {
                unsigned char temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }
    char codes[256][MAX_TREE_HT] = {{0}};
    generateShannonFanoCodes(0, size - 1, freq, data, codes);
    FILE *out = fopen(outputFile, "wb");
    if (!out) { MessageBox(NULL, "Cannot open output file", "Error", MB_OK); return; }
    fwrite(freq, sizeof(int), 256, out);
    rewind(in);
    unsigned char buffer = 0;
    int bitCount = 0;
    while (fread(&c, 1, 1, in)) {
        char* code = codes[c];
        for (int i = 0; code[i]; i++) {
            buffer <<= 1;
            if (code[i] == '1') buffer |= 1;
            bitCount++;
            if (bitCount == 8) {
                fwrite(&buffer, 1, 1, out);
                bitCount = 0;
                buffer = 0;
            }
        }
    }
    if (bitCount > 0) {
        buffer <<= (8 - bitCount);
        fwrite(&buffer, 1, 1, out);
    }

    fclose(in);
    fclose(out);

    MessageBox(NULL, "File compressed successfully -> compressed.shannonfano", "Success", MB_OK);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_COMMAND:
        if (LOWORD(wParam) == 1) { // Button ID = 1
            char szFile[MAX_PATH] = {0};
            OPENFILENAME ofn;
            ZeroMemory(&ofn, sizeof(ofn));
            ofn.lStructSize = sizeof(ofn);
            ofn.hwndOwner = hwnd;
            ofn.lpstrFile = szFile;
            ofn.nMaxFile = sizeof(szFile);
            ofn.lpstrFilter = "All Files\0*.*\0Text Files\0*.TXT\0";
            ofn.nFilterIndex = 1;
            ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

            if (GetOpenFileName(&ofn)) {
                compressFile(szFile, "compressed.shannonfano");
            }
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow) {
    const char CLASS_NAME[] = "ShannonFanoGUI";

    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, "Shannon Fano Compressor",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 400, 200,
        NULL, NULL, hInstance, NULL
    );

    CreateWindow(
        "BUTTON", "Select File to Compress",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        100, 70, 200, 40, hwnd, (HMENU)1, hInstance, NULL
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
