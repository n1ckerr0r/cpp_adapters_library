#include <unordered_map>
#include <vector>
#include <utility>
#include "linkedlist.h"

#ifndef AGGREGATEBYKEY_H
#define AGGREGATEBYKEY_H

template<typename Value, typename Accumulator, typename Func, typename KeySelector>
struct AggregateByKeyAdapter {
    Accumulator initial;
    Func func;
    KeySelector key_selector;

    AggregateByKeyAdapter(Accumulator initial, Func func, KeySelector key_selector)
        : initial(std::move(initial)), func(std::move(func)), key_selector(std::move(key_selector)) {}

    template<typename T>
    auto operator()(linkedlist<T>&& list) const {
        using Key = decltype(key_selector(std::declval<T>()));
        using Acc = std::decay_t<Accumulator>;

        std::unordered_map<Key, Acc> map;
        std::vector<Key> key_order;

        for (const auto& value : list) {
            Key key = key_selector(value);
            if (!map.contains(key)) {
                map[key] = initial;
                key_order.push_back(key);
            }
            func(value, map[key]);
        }

        linkedlist<std::pair<Key, Acc>> result;
        for (const auto& key : key_order) {
            result.push_back({key, map[key]});
        }

        return result;
    }
};

template<typename Accumulator, typename Func, typename KeySelector>
auto AggregateByKey(Accumulator initial, Func func, KeySelector key_selector) {
    return AggregateByKeyAdapter<Accumulator, Accumulator, Func, KeySelector>(
        std::move(initial), std::move(func), std::move(key_selector));
}

#endif // AGGREGATEBYKEY_H
