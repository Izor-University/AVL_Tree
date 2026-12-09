#ifndef GUI_MODEL_HPP
#define GUI_MODEL_HPP

#include "AVLTree.hpp"
#include "Set.hpp"
#include "ValueProfile.hpp"

// Порядок соответствует списку действий в окне.
enum class GuiAction {
    Add, Remove, Find, Show, Clear, Traversal, Subtree, ContainsSubtree,
    Merge, Union, Intersection, Difference, Subset, Equal, Map, Where,
    Reduce, Save, Load, SaveTraversal, LoadTraversal, Height, Generate, CallFunction
};

template <class T>
T ReadGuiValue(const std::string fields[]) {
    T value{};
    DecodeValue(fields[0], value);
    return value;
}

template <>
inline std::string ReadGuiValue<std::string>(const std::string fields[]) {
    return fields[0];
}

template <>
inline Student ReadGuiValue<Student>(const std::string fields[]) {
    int id, date;
    DecodeValue(fields[0], id);
    DecodeValue(fields[1], date);
    return Student(id, fields[2], fields[3], fields[4], date, fields[5]);
}

template <>
inline Teacher ReadGuiValue<Teacher>(const std::string fields[]) {
    int id, date;
    DecodeValue(fields[0], id);
    DecodeValue(fields[1], date);
    return Teacher(id, fields[2], fields[3], fields[4], date, fields[5]);
}

template <class T>
void WriteGuiValue(std::ostringstream& out, const T& value) {
    out << value;
}

inline void WriteGuiValue(std::ostringstream& out, const Student& value) {
    out << "ID=" << value.GetID() << " " << value.GetLastName() << " " << value.GetFirstName()
        << " " << value.GetMiddleName() << ", " << value.GetBirthDate() << ", " << value.GetGroup();
}

inline void WriteGuiValue(std::ostringstream& out, const Teacher& value) {
    out << "ID=" << value.GetID() << " " << value.GetLastName() << " " << value.GetFirstName()
        << " " << value.GetMiddleName() << ", " << value.GetBirthDate() << ", " << value.GetDepartment();
}

template <class T>
void WriteGuiValues(std::ostringstream& out, const DynamicArray<T>& values) {
    if (values.Empty()) {
        out << "(пусто)\r\n";
    }
    for (const T& value : values) {
        WriteGuiValue(out, value);
        out << "\r\n";
    }
}

template <class T>
void CallGuiFunction(std::ostringstream&, const std::string[]) {
    throw std::invalid_argument("Вызов доступен только для типа «Функция»");
}

template <>
inline void CallGuiFunction<FunctionValue>(std::ostringstream& out, const std::string fields[]) {
    FunctionValue value = ReadGuiValue<FunctionValue>(fields);
    int argument;
    DecodeValue(fields[1], argument);
    out << "Результат: " << value.Apply(argument);
}

template <class T>
class GuiModel {
private:
    AVLTree<T> trees[2];
    Set<T> sets[2];

public:
    std::string Execute(int collection, GuiAction action, TraversalOrder order,
                     const std::string fields[], const std::string& savedText) {
        if (collection < 0 || collection > 3) {
            throw std::invalid_argument("Invalid collection");
        }
        bool isTree = collection < 2;
        int index = collection % 2;
        AVLTree<T>& tree = trees[index];
        AVLTree<T>& otherTree = trees[1 - index];
        Set<T>& set = sets[index];
        Set<T>& otherSet = sets[1 - index];
        std::ostringstream out;

        switch (action) {
        case GuiAction::Add: {
            T value = ReadGuiValue<T>(fields);
            std::size_t before = isTree ? tree.Size() : set.Size();
            if (isTree) tree.Insert(value); else set.Add(value);
            std::size_t after = isTree ? tree.Size() : set.Size();
            out << (after == before ? "Такой ключ уже существует." : "Элемент добавлен.");
            break;
        }
        case GuiAction::Remove: {
            T value = ReadGuiValue<T>(fields);
            bool removed = isTree ? tree.Erase(value) : set.Remove(value);
            out << (removed ? "Элемент удалён." : "Ключ не найден.");
            break;
        }
        case GuiAction::Find: {
            T value = ReadGuiValue<T>(fields);
            out << ((isTree ? tree.Contains(value) : set.Contains(value)) ? "Ключ найден." : "Ключ не найден.");
            break;
        }
        case GuiAction::Show:
            WriteGuiValues(out, isTree ? tree.Values() : set.Values());
            break;
        case GuiAction::Clear:
            if (isTree) tree.Clear(); else set.Clear();
            out << "Коллекция очищена.";
            break;
        case GuiAction::Traversal:
            if (!isTree) throw std::invalid_argument("Обход доступен только для дерева");
            WriteGuiValues(out, tree.Values(order));
            break;
        case GuiAction::Subtree:
            if (!isTree) throw std::invalid_argument("Поддерево доступно только для дерева");
            WriteGuiValues(out, tree.Subtree(ReadGuiValue<T>(fields)).Values());
            break;
        case GuiAction::ContainsSubtree:
            if (!isTree) throw std::invalid_argument("Поддерево доступно только для дерева");
            out << (tree.ContainsSubtree(otherTree) ? "Второе дерево является поддеревом." : "Второе дерево не является поддеревом.");
            break;
        case GuiAction::Merge:
            if (!isTree) throw std::invalid_argument("Объединение деревьев доступно только для дерева");
            WriteGuiValues(out, tree.Merged(otherTree).Values());
            break;
        case GuiAction::Union:
            if (isTree) throw std::invalid_argument("Выберите множество для этой операции");
            WriteGuiValues(out, set.Union(otherSet).Values());
            break;
        case GuiAction::Intersection:
            if (isTree) throw std::invalid_argument("Выберите множество для этой операции");
            WriteGuiValues(out, set.Intersection(otherSet).Values());
            break;
        case GuiAction::Difference:
            if (isTree) throw std::invalid_argument("Выберите множество для этой операции");
            WriteGuiValues(out, set.Difference(otherSet).Values());
            break;
        case GuiAction::Subset:
            if (isTree) throw std::invalid_argument("Выберите множество для этой операции");
            out << (set.IsSubsetOf(otherSet) ? "Активное множество является подмножеством." : "Активное множество не является подмножеством.");
            break;
        case GuiAction::Equal:
            if (isTree) throw std::invalid_argument("Выберите множество для этой операции");
            out << (set == otherSet ? "Множества равны." : "Множества различаются.");
            break;
        case GuiAction::Map:
            WriteGuiValues(out, isTree ? tree.Map(ValueProfile<T>::Map).Values() : set.Map(ValueProfile<T>::Map).Values());
            break;
        case GuiAction::Where:
            WriteGuiValues(out, isTree ? tree.Where(ValueProfile<T>::Where).Values() : set.Where(ValueProfile<T>::Where).Values());
            break;
        case GuiAction::Reduce: {
            auto count = [](const T&, std::size_t sum) { return sum + 1; };
            out << "Количество: " << (isTree ? tree.Reduce(std::size_t(0), count) : set.Reduce(std::size_t(0), count));
            break;
        }
        case GuiAction::Save:
            return isTree ? tree.Serialize() : set.Serialize();
        case GuiAction::Load:
            if (isTree) tree = AVLTree<T>::Deserialize(savedText); else set = Set<T>::Deserialize(savedText);
            out << "Коллекция восстановлена.";
            break;
        case GuiAction::SaveTraversal:
            if (!isTree) throw std::invalid_argument("Формат обхода доступен только для дерева");
            return tree.SerializeTraversal(order);
        case GuiAction::LoadTraversal:
            if (!isTree) throw std::invalid_argument("Формат обхода доступен только для дерева");
            tree = AVLTree<T>::DeserializeTraversal(savedText, order);
            out << "Дерево восстановлено.";
            break;
        case GuiAction::Height:
            out << "Высота: " << (isTree ? tree.GetHeight() : set.GetHeight())
                << "; АВЛ-баланс: " << ((isTree ? tree.IsBalanced() : set.IsBalanced()) ? "да" : "нет");
            break;
        case GuiAction::Generate: {
            int count, minimum, maximum, seedInput;
            DecodeValue(fields[0], count);
            DecodeValue(fields[1], minimum);
            DecodeValue(fields[2], maximum);
            DecodeValue(fields[3], seedInput);
            if (count < 0 || count > 100000 || minimum < 0 || maximum > 1000000 || minimum > maximum || seedInput < 0)
                throw std::invalid_argument("Проверьте параметры генерации");
            unsigned int seed = static_cast<unsigned int>(seedInput);
            unsigned int range = static_cast<unsigned int>(maximum - minimum + 1);
            for (int i = 0; i < count; ++i) {
                seed = seed * 1664525u + 1013904223u;
                T value = ValueProfile<T>::Generate(minimum + static_cast<int>(seed % range));
                if (isTree) tree.Insert(value); else set.Add(value);
            }
            out << "Попыток: " << count << "; размер: " << (isTree ? tree.Size() : set.Size());
            break;
        }
        case GuiAction::CallFunction:
            CallGuiFunction<T>(out, fields);
            break;
        }
        return out.str();
    }
};

#endif // GUI_MODEL_HPP
