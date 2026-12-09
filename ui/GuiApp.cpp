#include "GuiModel.hpp"
#include <windows.h>
#undef GetMessage

namespace {
enum ControlId {
    TypeId = 100, CollectionId, ActionId, OrderId, RunId,
    FieldId = 200, SavedId = 210, ResultId = 211
};

struct WindowData {
    HWND type, collection, action, order, fields[6], labels[6], saved, result, hint;
    HFONT font;
    GuiModel<int> integers;
    GuiModel<double> reals;
    GuiModel<Complex> complex;
    GuiModel<std::string> strings;
    GuiModel<FunctionValue> functions;
    GuiModel<Student> students;
    GuiModel<Teacher> teachers;
};

HWND AddControl(HWND parent, const wchar_t* kind, const wchar_t* text, DWORD style,
                int x, int y, int width, int height, int id, HFONT font) {
    HWND control = CreateWindowExW(0, kind, text, WS_CHILD | WS_VISIBLE | style,
                                   x, y, width, height, parent,
                                   reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                                   GetModuleHandleW(nullptr), nullptr);
    SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    return control;
}

void AddItem(HWND combo, const wchar_t* text) {
    SendMessageW(combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(text));
}

int Selected(HWND combo) {
    return static_cast<int>(SendMessageW(combo, CB_GETCURSEL, 0, 0));
}

std::string ReadText(HWND control) {
    int length = GetWindowTextLengthW(control);
    DynamicArray<wchar_t> wide(length + 1);
    GetWindowTextW(control, &wide[0], length + 1);
    int bytes = WideCharToMultiByte(CP_UTF8, 0, &wide[0], -1, nullptr, 0, nullptr, nullptr);
    if (bytes <= 0) throw std::runtime_error("Cannot convert input to UTF-8");
    DynamicArray<char> utf8(bytes);
    WideCharToMultiByte(CP_UTF8, 0, &wide[0], -1, &utf8[0], bytes, nullptr, nullptr);
    return std::string(&utf8[0]);
}

void SetUtf8Text(HWND control, const char* text) {
    int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, nullptr, 0);
    if (length <= 0) {
        SetWindowTextW(control, L"Ошибка преобразования текста");
        return;
    }
    DynamicArray<wchar_t> wide(length);
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, &wide[0], length);
    SetWindowTextW(control, &wide[0]);
}

void UpdateHints(WindowData& data) {
    int type = Selected(data.type);
    GuiAction action = static_cast<GuiAction>(Selected(data.action));
    const wchar_t* labels[6] = {L"Значение", L"", L"", L"", L"", L""};
    const wchar_t* hint = L"В парных операциях используется другое дерево или множество того же типа.";
    if (action == GuiAction::Generate) {
        labels[0] = L"Количество (0–100000)";
        labels[1] = L"Минимум (от 0)";
        labels[2] = L"Максимум (до 1000000)";
        labels[3] = L"Начальное значение";
        hint = L"Генерация добавляет значения к активной коллекции; одинаковые ключи не повторяются.";
    } else if (action == GuiAction::CallFunction) {
        labels[0] = L"ID функции: 1, 2 или 3";
        labels[1] = L"Целый аргумент";
        hint = L"Выберите тип «Функция». 1 — значение, 2 — половина, 3 — знак.";
    } else if (type == 5 || type == 6) {
        labels[0] = L"ID";
        labels[1] = L"Дата: ГГГГММДД";
        labels[2] = L"Имя";
        labels[3] = L"Отчество";
        labels[4] = L"Фамилия";
        labels[5] = type == 5 ? L"Группа" : L"Кафедра";
    } else if (type == 2) {
        labels[0] = L"Комплексное число: (2,3)";
    } else if (type == 4) {
        labels[0] = L"ID функции: 1, 2 или 3";
    }
    if (action == GuiAction::Load || action == GuiAction::LoadTraversal)
        hint = L"Вставьте сохранённый текст в поле «Текст для сохранения и загрузки» и нажмите «Выполнить».";
    else if (action == GuiAction::Save || action == GuiAction::SaveTraversal)
        hint = L"Представление появится в поле ниже: его можно выделить и скопировать.";
    else if (action == GuiAction::Map || action == GuiAction::Where)
        hint = L"Применяется готовая операция для выбранного типа, как в консольном меню; исходные данные сохраняются.";
    for (int i = 0; i < 6; ++i) {
        SetWindowTextW(data.labels[i], labels[i]);
        ShowWindow(data.labels[i], labels[i][0] ? SW_SHOW : SW_HIDE);
        ShowWindow(data.fields[i], labels[i][0] ? SW_SHOW : SW_HIDE);
    }
    SetWindowTextW(data.hint, hint);
}

std::string Execute(WindowData& data, int collection, GuiAction action, TraversalOrder order,
                 const std::string fields[], const std::string& saved) {
    switch (Selected(data.type)) {
    case 0: return data.integers.Execute(collection, action, order, fields, saved);
    case 1: return data.reals.Execute(collection, action, order, fields, saved);
    case 2: return data.complex.Execute(collection, action, order, fields, saved);
    case 3: return data.strings.Execute(collection, action, order, fields, saved);
    case 4: return data.functions.Execute(collection, action, order, fields, saved);
    case 5: return data.students.Execute(collection, action, order, fields, saved);
    case 6: return data.teachers.Execute(collection, action, order, fields, saved);
    default: throw std::invalid_argument("Invalid value type");
    }
}

void RunAction(WindowData& data) {
    try {
        std::string fields[6];
        for (int i = 0; i < 6; ++i) fields[i] = ReadText(data.fields[i]);
        GuiAction action = static_cast<GuiAction>(Selected(data.action));
        TraversalOrder order = static_cast<TraversalOrder>(Selected(data.order) + 1);
        std::string result = Execute(data, Selected(data.collection), action, order, fields, ReadText(data.saved));
        if (action == GuiAction::Save || action == GuiAction::SaveTraversal) {
            SetUtf8Text(data.saved, result.c_str());
            SetWindowTextW(data.result, L"Представление готово. Его можно скопировать из поля выше.");
        } else {
            SetUtf8Text(data.result, result.c_str());
        }
    } catch (const Exception& error) {
        std::ostringstream message;
        message << "Ошибка: " << error.GetMessage();
        SetUtf8Text(data.result, message.str().c_str());
    } catch (const std::exception& error) {
        std::ostringstream message;
        message << "Ошибка: " << error.what();
        SetUtf8Text(data.result, message.str().c_str());
    }
}

void CreateControls(HWND window, WindowData& data) {
    data.font = CreateFontW(-18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                            DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    AddControl(window, L"STATIC", L"Тип данных", 0, 20, 16, 200, 24, 0, data.font);
    AddControl(window, L"STATIC", L"Активная коллекция", 0, 300, 16, 220, 24, 0, data.font);
    AddControl(window, L"STATIC", L"Порядок обхода", 0, 580, 16, 220, 24, 0, data.font);
    data.type = AddControl(window, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, 20, 42, 260, 250, TypeId, data.font);
    data.collection = AddControl(window, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, 300, 42, 260, 180, CollectionId, data.font);
    data.order = AddControl(window, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, 580, 42, 260, 200, OrderId, data.font);
    const wchar_t* types[] = {L"Целое число", L"Вещественное число", L"Комплексное число", L"Текст", L"Функция", L"Студент", L"Преподаватель"};
    const wchar_t* collections[] = {L"Дерево 1", L"Дерево 2", L"Множество 1", L"Множество 2"};
    const wchar_t* orders[] = {L"КЛП", L"КПЛ", L"ЛКП", L"ЛПК", L"ПКЛ", L"ПЛК"};
    for (const wchar_t* text : types) AddItem(data.type, text);
    for (const wchar_t* text : collections) AddItem(data.collection, text);
    for (const wchar_t* text : orders) AddItem(data.order, text);
    SendMessageW(data.type, CB_SETCURSEL, 0, 0);
    SendMessageW(data.collection, CB_SETCURSEL, 0, 0);
    SendMessageW(data.order, CB_SETCURSEL, 2, 0);

    AddControl(window, L"STATIC", L"Действие", 0, 20, 86, 200, 24, 0, data.font);
    data.action = AddControl(window, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, 20, 112, 540, 450, ActionId, data.font);
    const wchar_t* actions[] = {
        L"Добавить", L"Удалить", L"Найти", L"Показать элементы", L"Очистить",
        L"Обход дерева", L"Извлечь поддерево", L"Проверить второе поддерево", L"Объединить деревья",
        L"Объединение множеств", L"Пересечение множеств", L"Разность множеств", L"Проверить подмножество", L"Сравнить множества",
        L"Преобразовать (Map)", L"Отфильтровать (Where)", L"Подсчитать (Reduce)",
        L"Сохранить в текст", L"Загрузить из текста", L"Сохранить с обходом", L"Загрузить с обходом",
        L"Высота и баланс", L"Сгенерировать элементы", L"Вызвать функцию"
    };
    for (const wchar_t* text : actions) AddItem(data.action, text);
    SendMessageW(data.action, CB_SETCURSEL, 0, 0);
    AddControl(window, L"BUTTON", L"Выполнить", BS_PUSHBUTTON | WS_TABSTOP, 580, 110, 260, 36, RunId, data.font);
    data.hint = AddControl(window, L"STATIC", L"", 0, 20, 157, 820, 42, 0, data.font);

    for (int i = 0; i < 6; ++i) {
        int x = 20 + (i % 3) * 280;
        int y = 202 + (i / 3) * 72;
        data.labels[i] = AddControl(window, L"STATIC", L"", 0, x, y, 265, 24, 0, data.font);
        data.fields[i] = AddControl(window, L"EDIT", L"", WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP,
                                    x, y + 25, 260, 28, FieldId + i, data.font);
    }
    AddControl(window, L"STATIC", L"Текст для сохранения и загрузки", 0, 20, 351, 500, 24, 0, data.font);
    data.saved = AddControl(window, L"EDIT", L"", WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL | WS_TABSTOP,
                            20, 378, 820, 95, SavedId, data.font);
    AddControl(window, L"STATIC", L"Результат", 0, 20, 486, 200, 24, 0, data.font);
    data.result = AddControl(window, L"EDIT", L"", WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL | ES_READONLY | WS_TABSTOP,
                             20, 513, 820, 160, ResultId, data.font);
    UpdateHints(data);
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    WindowData* data = reinterpret_cast<WindowData*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    switch (message) {
    case WM_CREATE:
        try {
            data = new WindowData();
            SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(data));
            CreateControls(window, *data);
        } catch (...) {
            delete data;
            SetWindowLongPtrW(window, GWLP_USERDATA, 0);
            return -1;
        }
        return 0;
    case WM_COMMAND:
        if (data && LOWORD(wParam) == RunId && HIWORD(wParam) == BN_CLICKED) RunAction(*data);
        if (data && (LOWORD(wParam) == TypeId || LOWORD(wParam) == ActionId) && HIWORD(wParam) == CBN_SELCHANGE)
            UpdateHints(*data);
        return 0;
    case WM_DESTROY:
        if (data) {
            DeleteObject(data->font);
            delete data;
            SetWindowLongPtrW(window, GWLP_USERDATA, 0);
        }
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(window, message, wParam, lParam);
    }
}
} // namespace

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show) {
    const wchar_t className[] = L"Lab1GuiWindow";
    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    windowClass.lpszClassName = className;
    if (!RegisterClassW(&windowClass)) return 1;
    HWND window = CreateWindowExW(0, className, L"АВЛ-дерево и множество",
                                  WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                                  CW_USEDEFAULT, CW_USEDEFAULT, 880, 735,
                                  nullptr, nullptr, instance, nullptr);
    if (!window) return 1;
    ShowWindow(window, show);
    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(window, &message)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    return static_cast<int>(message.wParam);
}
