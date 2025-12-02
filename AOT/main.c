#include <windows.h>
#include <commdlg.h>

// IDs dos controles
#define ID_EDIT 1
#define ID_BUTTON 2

// Variáveis globais
HWND hEdit;
HWND hButton; // Adicione esta variável para o botão
char* fileContent = NULL;
DWORD fileSize = 0;

// Protótipo das funções
void LoadFile();
void SaveFile();

// Forçar o uso do Common Controls versão 5 para tema clássico
#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='5.82.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE:
            // Criar caixa de texto editável
            hEdit = CreateWindowEx(
                WS_EX_CLIENTEDGE,
                "EDIT",
                "",
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL,
                10, 10, 760, 400,
                hwnd,
                (HMENU)ID_EDIT,
                ((LPCREATESTRUCT)lParam)->hInstance,
                NULL
            );

            // Definindo a janela como "always on top"
            SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

            // Criar botão de salvar
            hButton = CreateWindow( // Atribuir a hButton
                "BUTTON",
                "Salvar",
                WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                680, 420, 90, 30,
                hwnd,
                (HMENU)ID_BUTTON,
                ((LPCREATESTRUCT)lParam)->hInstance,
                NULL
            );

            // Carregar arquivo inicial
            LoadFile();
            return 0;

        case WM_COMMAND:
            if (LOWORD(wParam) == ID_BUTTON) {
                SaveFile();
            }
            return 0;

        case WM_SIZE:
            {
                // Obter dimensões da área cliente
                int clientWidth = LOWORD(lParam);
                int clientHeight = HIWORD(lParam);

                // Redimensionar caixa de texto
                if (hEdit) {
                    MoveWindow(hEdit,
                              10, 10,
                              clientWidth - 20,
                              clientHeight - 60,
                              TRUE);
                }

                // Reposicionar botão (canto inferior direito com margem)
                if (hButton) {
                    int buttonWidth = 90;
                    int buttonHeight = 30;
                    int margin = 10;

                    MoveWindow(hButton,
                              clientWidth - buttonWidth - margin, // X: largura total - largura do botão - margem
                              clientHeight - buttonHeight - margin, // Y: altura total - altura do botão - margem
                              buttonWidth,
                              buttonHeight,
                              TRUE);
                }
            }
            break;

        case WM_DESTROY:
            if (fileContent) {
                free(fileContent);
            }
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void LoadFile() {
    HANDLE hFile = CreateFile("texto.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

    if (hFile != INVALID_HANDLE_VALUE) {
        fileSize = GetFileSize(hFile, NULL);
        if (fileSize != INVALID_FILE_SIZE) {
            fileContent = (char*)malloc(fileSize + 1);
            DWORD bytesRead;
            if (ReadFile(hFile, fileContent, fileSize, &bytesRead, NULL)) {
                fileContent[fileSize] = '\0';
                SetWindowText(hEdit, fileContent);
            }
        }
        CloseHandle(hFile);
    } else {
        // Se o arquivo não existir, criar um vazio
        SetWindowText(hEdit, "");
    }
}

void SaveFile() {
    HANDLE hFile = CreateFile("texto.txt", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

    if (hFile != INVALID_HANDLE_VALUE) {
        int textLength = GetWindowTextLength(hEdit);
        char* buffer = (char*)malloc(textLength + 1);

        if (buffer) {
            GetWindowText(hEdit, buffer, textLength + 1);
            DWORD bytesWritten;
            WriteFile(hFile, buffer, textLength, &bytesWritten, NULL);
            free(buffer);
        }
        CloseHandle(hFile);

        // Atualizar mensagem de confirmação
        //MessageBox(NULL, "Arquivo salvo com sucesso!", "Sucesso", MB_OK | MB_ICONINFORMATION);
    } else {
        MessageBox(NULL, "Erro ao salvar o arquivo!", "Erro", MB_OK | MB_ICONERROR);
    }
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
    const char CLASS_NAME[] = "TextEditorWindow";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        "Tarefas Pendentes",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 500,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) {
        return 0;
    }

    ShowWindow(hwnd, nShowCmd);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
