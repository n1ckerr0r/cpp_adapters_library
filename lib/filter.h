#include <iostream>

#ifndef FILTER_H
#define FILTER_H

template<typename Predicate>
struct FilterAdapter {
    Predicate pred;

    explicit FilterAdapter(Predicate pred): pred(std::move(pred)){}

    template<typename T>
    auto operator()(linkedlist<T>&& list) const {
        for (auto it = list.begin(); it != list.end(); it++) {
            if (!pred(*it)) {
                list.erase(it);
            }
        }
        return std::move(list);
    }
};

template<typename Predicate>
auto Filter(Predicate pred) {
    return FilterAdapter<Predicate>(std::move(pred));
}

#endif// FILTER_H
