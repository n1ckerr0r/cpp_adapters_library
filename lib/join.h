#include <iostream>

#ifndef JOIN_H
#define JOIN_H

template <typename Base, typename Joined>
struct JoinResult {
    Base base;
    std::optional<Joined> joined;

    bool operator==(const JoinResult<Base, Joined>& other) const {
        return base == other.base && joined == other.joined;
    }
};

template<typename List>
struct JoinAdapter {
    List list2;

    explicit JoinAdapter(List list2) : list2(list2){}

    template<typename T>
    auto operator()(linkedlist<T>&& list1) const {
        using Key = typename T::key_type;
        using BaseValue = typename T::value_type;
        using JoinedValue = typename T::value_type;

        linkedlist<JoinResult<BaseValue, JoinedValue>> result;

        for (const auto& value1 : list1) {
            std::optional<JoinedValue> match = std::nullopt;

            for (const auto& value2 : list2) {
                if (value1.key == value2.key) {
                    match = value2.value;
                    break;
                }
            }
            result.push_back(JoinResult<BaseValue, JoinedValue>{value1.value, match});
        }
        return std::move(result);
    }
};

template<typename List>
auto Join(List list) {
    return JoinAdapter<List>(std::move(list));
}

template<typename T, typename List>
auto operator|(linkedlist<T>& list1, const JoinAdapter<List>& adapter) {
    return adapter(linkedlist<T>(list1));
}

#endif
