#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <commctrl.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cwchar>
#include <cwctype>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#pragma comment(lib, "comctl32.lib")
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

namespace Strings {
    constexpr const wchar_t* APP_TITLE = L"Учёт личных расходов";
    constexpr const wchar_t* BTN_ADD = L"Добавить расход";
    constexpr const wchar_t* BTN_DELETE = L"Удалить";
    constexpr const wchar_t* EMPTY_PLACEHOLDER = L"Пока нет расходов. Нажмите \"Добавить\"";

    constexpr const wchar_t* COL_AMOUNT = L"Сумма";
    constexpr const wchar_t* COL_CATEGORY = L"Категория";
    constexpr const wchar_t* COL_DATETIME = L"Дата и время";

    constexpr const wchar_t* CONFIRM_DEL_TITLE = L"Подтверждение удаления";
    constexpr const wchar_t* CONFIRM_DEL_TEXT = L"Вы действительно хотите удалить выбранную запись?";

    constexpr const wchar_t* DLG_TITLE = L"Новый расход";
    constexpr const wchar_t* LBL_AMOUNT = L"Сумма (₽):";
    constexpr const wchar_t* LBL_CATEGORY = L"Категория:";
    constexpr const wchar_t* LBL_DATETIME = L"Дата и время:";
    constexpr const wchar_t* BTN_SAVE = L"Сохранить";
    constexpr const wchar_t* BTN_CANCEL = L"Отмена";

    constexpr const wchar_t* ERR_AMOUNT_EMPTY = L"Введите сумму расхода";
    constexpr const wchar_t* ERR_AMOUNT_NAN = L"Ошибка: введите корректное число";
    constexpr const wchar_t* ERR_AMOUNT_ZERO = L"Ошибка: сумма должна быть больше 0";
    constexpr const wchar_t* ERR_AMOUNT_DECIMALS = L"Ошибка: не более 2 знаков после запятой";
    constexpr const wchar_t* ERR_DATE_FUTURE = L"Ошибка: нельзя выбрать дату и время в будущем";

    constexpr int CATEGORY_COUNT = 4;
    constexpr const wchar_t* CATEGORIES[CATEGORY_COUNT] = {
        L"Еда",
        L"Транспорт",
        L"Развлечения",
        L"Другое"
    };
}

struct Expense {
    double amount = 0.0;
    std::wstring category;
    SYSTEMTIME dateTime{};
};

class ExpenseManager {
private:
    std::vector<Expense> items_;

public:
    void addExpense(double amount, const std::wstring& category, const SYSTEMTIME& dt) {
        items_.push_back(Expense{ amount, category, dt });
    }

    bool removeAt(size_t index) {
        if (index >= items_.size()) return false;
        items_.erase(items_.begin() + (ptrdiff_t)index);
        return true;
    }

    size_t count() const { return items_.size(); }
    const Expense& get(size_t index) const { return items_[index]; }
    bool isEmpty() const { return items_.empty(); }

    static std::wstring formatCurrency(double amount) {
        long long totalKopecks = std::llround(std::abs(amount) * 100.0);
        long long rubles = totalKopecks / 100;
        long long kopecks = totalKopecks % 100;

        std::wstring rubStr = std::to_wstring(rubles);
        std::wstring grouped;
        int cnt = 0;
        for (int i = (int)rubStr.size() - 1; i >= 0; --i) {
            if (cnt > 0 && cnt % 3 == 0) grouped.push_back(L' ');
            grouped.push_back(rubStr[(size_t)i]);
            ++cnt;
        }
        std::reverse(grouped.begin(), grouped.end());

        std::wostringstream oss;
        oss << grouped << L"," << std::setw(2) << std::setfill(L'0') << kopecks << L" ₽";
        return oss.str();
    }

    static std::wstring formatDateTime(const SYSTEMTIME& st) {
        wchar_t buf[32];
        std::swprintf(buf, 32, L"%02d.%02d.%04d %02d:%02d",
            st.wDay, st.wMonth, st.wYear, st.wHour, st.wMinute);
        return buf;
    }
};
struct AmountInput {
    HWND hwndEdit = nullptr;
    HWND hwndError = nullptr;

    void create(HWND parent, HINSTANCE hInst, HFONT hFont, int x, int y, int width, int editId) {
        hwndEdit = CreateWindowExW(
            WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
            x, y, width, 26,
            parent, (HMENU)(INT_PTR)editId, hInst, nullptr
        );
        SendMessageW(hwndEdit, WM_SETFONT, (WPARAM)hFont, TRUE);

        hwndError = CreateWindowExW(
            0, L"STATIC", L"",
            WS_CHILD | WS_VISIBLE,
            x, y + 29, width, 20,
            parent, nullptr, hInst, nullptr
        );
        SendMessageW(hwndError, WM_SETFONT, (WPARAM)hFont, TRUE);
    }

    bool validate(double& outAmount) const {
        wchar_t buf[128] = {};
        GetWindowTextW(hwndEdit, buf, 128);
        std::wstring s(buf);

        size_t first = s.find_first_not_of(L" \t\r\n");
        if (first == std::wstring::npos) {
            SetWindowTextW(hwndError, Strings::ERR_AMOUNT_EMPTY);
            return false;
        }
        size_t last = s.find_last_not_of(L" \t\r\n");
        s = s.substr(first, last - first + 1);

        if (s[0] == L'-') {
            SetWindowTextW(hwndError, Strings::ERR_AMOUNT_ZERO);
            return false;
        }

        int sepCount = 0;
        size_t sepPos = std::wstring::npos;
        bool hasDigits = false;

        for (size_t i = 0; i < s.size(); ++i) {
            wchar_t ch = s[i];
            if (std::iswdigit(ch)) {
                hasDigits = true;
            }
            else if (ch == L'.' || ch == L',') {
                ++sepCount;
                sepPos = i;
                s[i] = L'.';
            }
            else {
                SetWindowTextW(hwndError, Strings::ERR_AMOUNT_NAN);
                return false;
            }
        }

        if (!hasDigits || sepCount > 1 || sepPos == 0 || sepPos == s.size() - 1) {
            SetWindowTextW(hwndError, Strings::ERR_AMOUNT_NAN);
            return false;
        }

        if (sepPos != std::wstring::npos && (s.size() - sepPos - 1) > 2) {
            SetWindowTextW(hwndError, Strings::ERR_AMOUNT_DECIMALS);
            return false;
        }

        try {
            double val = std::stod(s);
            if (val <= 0.0 || !std::isfinite(val)) {
                SetWindowTextW(hwndError, Strings::ERR_AMOUNT_ZERO);
                return false;
            }
            outAmount = std::round(val * 100.0) / 100.0;
            SetWindowTextW(hwndError, L"");
            return true;
        }
        catch (...) {
            SetWindowTextW(hwndError, Strings::ERR_AMOUNT_NAN);
            return false;
        }
    }
};

struct DateTimeInput {
    HWND hwndPicker = nullptr;
    HWND hwndError = nullptr;

    void create(HWND parent, HINSTANCE hInst, HFONT hFont, int x, int y, int width, int pickerId) {
        hwndPicker = CreateWindowExW(
            0, DATETIMEPICK_CLASSW, L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | DTS_SHORTDATEFORMAT,
            x, y, width, 26,
            parent, (HMENU)(INT_PTR)pickerId, hInst, nullptr
        );
        SendMessageW(hwndPicker, WM_SETFONT, (WPARAM)hFont, TRUE);
        DateTime_SetFormat(hwndPicker, L"dd.MM.yyyy HH:mm");

        SYSTEMTIME now{};
        GetLocalTime(&now);
        DateTime_SetSystemtime(hwndPicker, GDT_VALID, &now);

        hwndError = CreateWindowExW(
            0, L"STATIC", L"",
            WS_CHILD | WS_VISIBLE,
            x, y + 29, width, 20,
            parent, nullptr, hInst, nullptr
        );
        SendMessageW(hwndError, WM_SETFONT, (WPARAM)hFont, TRUE);
    }

    bool validate(SYSTEMTIME& outDateTime) const {
        SYSTEMTIME selected{};
        if (DateTime_GetSystemtime(hwndPicker, &selected) != GDT_VALID) return false;
        selected.wSecond = 0;
        selected.wMilliseconds = 0;

        SYSTEMTIME now{};
        GetLocalTime(&now);
        now.wSecond = 59;
        now.wMilliseconds = 999;

        FILETIME ftSelected{}, ftNow{};
        SystemTimeToFileTime(&selected, &ftSelected);
        SystemTimeToFileTime(&now, &ftNow);

        if (CompareFileTime(&ftSelected, &ftNow) > 0) {
            SetWindowTextW(hwndError, Strings::ERR_DATE_FUTURE);
            return false;
        }

        SetWindowTextW(hwndError, L"");
        outDateTime = selected;
        return true;
    }
};

struct AddDialogState {
    ExpenseManager* manager = nullptr;
    HFONT hFont = nullptr;
    AmountInput amountField;
    DateTimeInput dateField;
    HWND hwndCombo = nullptr;
    HWND hwndBtnSave = nullptr;
    bool saved = false;

    void revalidateForm() const {
        double dummyAmount = 0.0;
        SYSTEMTIME dummyDt{};
        bool okAmount = amountField.validate(dummyAmount);
        bool okDate = dateField.validate(dummyDt);
        int catIdx = (int)SendMessageW(hwndCombo, CB_GETCURSEL, 0, 0);
        EnableWindow(hwndBtnSave, (okAmount && okDate && catIdx >= 0) ? TRUE : FALSE);
    }
};

constexpr int ID_DLG_EDIT_AMOUNT = 201;
constexpr int ID_DLG_COMBO_CAT = 202;
constexpr int ID_DLG_DTP_DATE = 203;
constexpr int ID_DLG_BTN_SAVE = 204;
constexpr int ID_DLG_BTN_CANCEL = 205;

LRESULT CALLBACK AddDialogProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    AddDialogState* state = (AddDialogState*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);

    switch (msg) {
    case WM_CREATE: {
        CREATESTRUCTW* cs = (CREATESTRUCTW*)lParam;
        state = (AddDialogState*)cs->lpCreateParams;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)state);

        HINSTANCE hInst = cs->hInstance;
        int x = 20, y = 16, w = 320;

        HWND lbl1 = CreateWindowExW(0, L"STATIC", Strings::LBL_AMOUNT, WS_CHILD | WS_VISIBLE, x, y, w, 20, hwnd, nullptr, hInst, nullptr);
        SendMessageW(lbl1, WM_SETFONT, (WPARAM)state->hFont, TRUE);
        state->amountField.create(hwnd, hInst, state->hFont, x, y + 22, w, ID_DLG_EDIT_AMOUNT);

        y += 78;
        HWND lbl2 = CreateWindowExW(0, L"STATIC", Strings::LBL_CATEGORY, WS_CHILD | WS_VISIBLE, x, y, w, 20, hwnd, nullptr, hInst, nullptr);
        SendMessageW(lbl2, WM_SETFONT, (WPARAM)state->hFont, TRUE);

        state->hwndCombo = CreateWindowExW(
            0, L"COMBOBOX", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST,
            x, y + 22, w, 140,
            hwnd, (HMENU)ID_DLG_COMBO_CAT, hInst, nullptr
        );
        SendMessageW(state->hwndCombo, WM_SETFONT, (WPARAM)state->hFont, TRUE);
        for (int i = 0; i < Strings::CATEGORY_COUNT; ++i) {
            SendMessageW(state->hwndCombo, CB_ADDSTRING, 0, (LPARAM)Strings::CATEGORIES[i]);
        }
        SendMessageW(state->hwndCombo, CB_SETCURSEL, 0, 0);

        y += 62;
        HWND lbl3 = CreateWindowExW(0, L"STATIC", Strings::LBL_DATETIME, WS_CHILD | WS_VISIBLE, x, y, w, 20, hwnd, nullptr, hInst, nullptr);
        SendMessageW(lbl3, WM_SETFONT, (WPARAM)state->hFont, TRUE);
        state->dateField.create(hwnd, hInst, state->hFont, x, y + 22, w, ID_DLG_DTP_DATE);

        y += 82;
        state->hwndBtnSave = CreateWindowExW(
            0, L"BUTTON", Strings::BTN_SAVE,
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
            x + 110, y, 100, 30,
            hwnd, (HMENU)ID_DLG_BTN_SAVE, hInst, nullptr
        );
        SendMessageW(state->hwndBtnSave, WM_SETFONT, (WPARAM)state->hFont, TRUE);

        HWND btnCancel = CreateWindowExW(
            0, L"BUTTON", Strings::BTN_CANCEL,
            WS_CHILD | WS_VISIBLE | WS_TABSTOP,
            x + 220, y, 100, 30,
            hwnd, (HMENU)ID_DLG_BTN_CANCEL, hInst, nullptr
        );
        SendMessageW(btnCancel, WM_SETFONT, (WPARAM)state->hFont, TRUE);

        state->revalidateForm();
        SetFocus(state->amountField.hwndEdit);
        return 0;
    }

    case WM_CTLCOLORSTATIC: {
        HDC hdc = (HDC)wParam;
        HWND hwndCtrl = (HWND)lParam;
        if (state && (hwndCtrl == state->amountField.hwndError || hwndCtrl == state->dateField.hwndError)) {
            SetTextColor(hdc, RGB(200, 30, 30));
            SetBkMode(hdc, TRANSPARENT);
            return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
        }
        break;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);
        if (state) {
            if ((id == ID_DLG_EDIT_AMOUNT && code == EN_CHANGE) ||
                (id == ID_DLG_COMBO_CAT && code == CBN_SELCHANGE)) {
                state->revalidateForm();
            }
            else if (id == ID_DLG_BTN_SAVE) {
                double amount = 0.0;
                SYSTEMTIME dt{};
                int catIdx = (int)SendMessageW(state->hwndCombo, CB_GETCURSEL, 0, 0);
                if (state->amountField.validate(amount) && state->dateField.validate(dt) && catIdx >= 0) {
                    state->manager->addExpense(amount, Strings::CATEGORIES[catIdx], dt);
                    state->saved = true;
                    DestroyWindow(hwnd);
                }
            }
            else if (id == ID_DLG_BTN_CANCEL) {
                DestroyWindow(hwnd);
            }
        }
        return 0;
    }

    case WM_NOTIFY: {
        NMHDR* nmhdr = (NMHDR*)lParam;
        if (state && nmhdr->idFrom == ID_DLG_DTP_DATE && nmhdr->code == DTN_DATETIMECHANGE) {
            state->revalidateForm();
        }
        return 0;
    }

    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}
bool ShowAddExpenseModal(HWND parent, HINSTANCE hInst, HFONT hFont, ExpenseManager& manager) {
    AddDialogState state{};
    state.manager = &manager;
    state.hFont = hFont;

    RECT rcParent{};
    GetWindowRect(parent, &rcParent);
    int dlgW = 376, dlgH = 335;
    int posX = rcParent.left + ((rcParent.right - rcParent.left) - dlgW) / 2;
    int posY = rcParent.top + ((rcParent.bottom - rcParent.top) - dlgH) / 2;

    EnableWindow(parent, FALSE);

    HWND hwndDlg = CreateWindowExW(
        WS_EX_DLGMODALFRAME, L"ExpenseAddDlgClass", Strings::DLG_TITLE,
        WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
        posX, posY, dlgW, dlgH,
        parent, nullptr, hInst, &state
    );

    MSG msg{};
    while (IsWindow(hwndDlg) && GetMessageW(&msg, nullptr, 0, 0)) {
        if (!IsDialogMessageW(hwndDlg, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    return state.saved;
}

constexpr int ID_MAIN_BTN_ADD = 101;
constexpr int ID_MAIN_BTN_DELETE = 102;
constexpr int ID_MAIN_LISTVIEW = 103;
constexpr int ID_MAIN_EMPTY_LBL = 104;

struct MainWindowState {
    ExpenseManager manager;
    HFONT hFont = nullptr;
    HWND hwndBtnAdd = nullptr;
    HWND hwndBtnDelete = nullptr;
    HWND hwndList = nullptr;
    HWND hwndEmptyLabel = nullptr;

    void refreshTable() {
        ListView_DeleteAllItems(hwndList);

        if (manager.isEmpty()) {
            ShowWindow(hwndList, SW_HIDE);
            ShowWindow(hwndEmptyLabel, SW_SHOW);
            EnableWindow(hwndBtnDelete, FALSE);
            return;
        }

        ShowWindow(hwndEmptyLabel, SW_HIDE);
        ShowWindow(hwndList, SW_SHOW);

        for (size_t i = 0; i < manager.count(); ++i) {
            const Expense& item = manager.get(i);
            std::wstring amountStr = ExpenseManager::formatCurrency(item.amount);
            std::wstring dateStr = ExpenseManager::formatDateTime(item.dateTime);

            LVITEMW lvi{};
            lvi.mask = LVIF_TEXT;
            lvi.iItem = (int)i;
            lvi.pszText = (wchar_t*)amountStr.c_str();
            ListView_InsertItem(hwndList, &lvi);

            ListView_SetItemText(hwndList, (int)i, 1, (wchar_t*)item.category.c_str());
            ListView_SetItemText(hwndList, (int)i, 2, (wchar_t*)dateStr.c_str());
        }

        int sel = ListView_GetNextItem(hwndList, -1, LVNI_SELECTED);
        EnableWindow(hwndBtnDelete, (sel != -1) ? TRUE : FALSE);
    }
};

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    MainWindowState* state = (MainWindowState*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);

    switch (msg) {
    case WM_CREATE: {
        CREATESTRUCTW* cs = (CREATESTRUCTW*)lParam;
        state = new MainWindowState();
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)state);

        HINSTANCE hInst = cs->hInstance;
        state->hFont = CreateFontW(
            -15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI"
        );

        state->hwndBtnAdd = CreateWindowExW(
            0, L"BUTTON", Strings::BTN_ADD,
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            16, 14, 150, 32,
            hwnd, (HMENU)ID_MAIN_BTN_ADD, hInst, nullptr
        );
        SendMessageW(state->hwndBtnAdd, WM_SETFONT, (WPARAM)state->hFont, TRUE);

        state->hwndBtnDelete = CreateWindowExW(
            0, L"BUTTON", Strings::BTN_DELETE,
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            176, 14, 110, 32,
            hwnd, (HMENU)ID_MAIN_BTN_DELETE, hInst, nullptr
        );
        SendMessageW(state->hwndBtnDelete, WM_SETFONT, (WPARAM)state->hFont, TRUE);

        state->hwndList = CreateWindowExW(
            WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
            WS_CHILD | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
            16, 58, 560, 320,
            hwnd, (HMENU)ID_MAIN_LISTVIEW, hInst, nullptr
        );
        SendMessageW(state->hwndList, WM_SETFONT, (WPARAM)state->hFont, TRUE);
        ListView_SetExtendedListViewStyle(state->hwndList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

        LVCOLUMNW lvc{};
        lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT;

        lvc.fmt = LVCFMT_RIGHT;
        lvc.cx = 150;
        lvc.pszText = (wchar_t*)Strings::COL_AMOUNT;
        ListView_InsertColumn(state->hwndList, 0, &lvc);

        lvc.fmt = LVCFMT_LEFT;
        lvc.cx = 210;
        lvc.pszText = (wchar_t*)Strings::COL_CATEGORY;
        ListView_InsertColumn(state->hwndList, 1, &lvc);

        lvc.fmt = LVCFMT_CENTER;
        lvc.cx = 190;
        lvc.pszText = (wchar_t*)Strings::COL_DATETIME;
        ListView_InsertColumn(state->hwndList, 2, &lvc);

        state->hwndEmptyLabel = CreateWindowExW(
            0, L"STATIC", Strings::EMPTY_PLACEHOLDER,
            WS_CHILD | WS_VISIBLE | SS_CENTER | SS_CENTERIMAGE,
            16, 58, 560, 320,
            hwnd, (HMENU)ID_MAIN_EMPTY_LBL, hInst, nullptr
        );
        SendMessageW(state->hwndEmptyLabel, WM_SETFONT, (WPARAM)state->hFont, TRUE);

        state->refreshTable();
        return 0;
    }

    case WM_SIZE: {
        if (state) {
            int w = LOWORD(lParam);
            int h = HIWORD(lParam);
            int tableW = std::max(200, w - 32);
            int tableH = std::max(100, h - 74);
            MoveWindow(state->hwndList, 16, 58, tableW, tableH, TRUE);
            MoveWindow(state->hwndEmptyLabel, 16, 58, tableW, tableH, TRUE);
        }
        return 0;
    }

    case WM_COMMAND: {
        if (!state) break;
        int id = LOWORD(wParam);
        HINSTANCE hInst = (HINSTANCE)GetWindowLongPtrW(hwnd, GWLP_HINSTANCE);

        if (id == ID_MAIN_BTN_ADD) {
            if (ShowAddExpenseModal(hwnd, hInst, state->hFont, state->manager)) {
                state->refreshTable();
            }
        }
        else if (id == ID_MAIN_BTN_DELETE) {
            int sel = ListView_GetNextItem(state->hwndList, -1, LVNI_SELECTED);
            if (sel != -1) {
                int ans = MessageBoxW(hwnd, Strings::CONFIRM_DEL_TEXT, Strings::CONFIRM_DEL_TITLE,
                    MB_YESNO | MB_ICONQUESTION);
                if (ans == IDYES) {
                    state->manager.removeAt((size_t)sel);
                    state->refreshTable();
                }
            }
        }
        return 0;
    }

    case WM_NOTIFY: {
        NMHDR* nmhdr = (NMHDR*)lParam;
        if (state && nmhdr->idFrom == ID_MAIN_LISTVIEW && nmhdr->code == LVN_ITEMCHANGED) {
            int sel = ListView_GetNextItem(state->hwndList, -1, LVNI_SELECTED);
            EnableWindow(state->hwndBtnDelete, (sel != -1) ? TRUE : FALSE);
        }
        return 0;
    }

    case WM_DESTROY: {
        if (state) {
            if (state->hFont) DeleteObject(state->hFont);
            delete state;
        }
        PostQuitMessage(0);
        return 0;
    }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    INITCOMMONCONTROLSEX icc{};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_LISTVIEW_CLASSES | ICC_DATE_CLASSES;
    InitCommonControlsEx(&icc);

    WNDCLASSEXW wcMain{};
    wcMain.cbSize = sizeof(wcMain);
    wcMain.lpfnWndProc = MainWndProc;
    wcMain.hInstance = hInstance;
    wcMain.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcMain.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcMain.lpszClassName = L"ExpenseMainWndClass";
    RegisterClassExW(&wcMain);

    WNDCLASSEXW wcDlg{};
    wcDlg.cbSize = sizeof(wcDlg);
    wcDlg.lpfnWndProc = AddDialogProc;
    wcDlg.hInstance = hInstance;
    wcDlg.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcDlg.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wcDlg.lpszClassName = L"ExpenseAddDlgClass";
    RegisterClassExW(&wcDlg);

    HWND hwndMain = CreateWindowExW(
        0, L"ExpenseMainWndClass", Strings::APP_TITLE,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 608, 440,
        nullptr, nullptr, hInstance, nullptr
    );

    ShowWindow(hwndMain, nCmdShow);
    UpdateWindow(hwndMain);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}

int main() {
    return wWinMain(GetModuleHandleW(nullptr), nullptr, nullptr, SW_SHOWDEFAULT);
}
