#include <iostream>
#include "linkedlist.h"

#ifndef TRANSFORM_H
#define TRANSFORM_H

template<typename Func>
struct TransformAdapter {
    Func func;

    explicit TransformAdapter(Func f) : func(std::move(f)) {}

    template<typename T>
    auto operator()(linkedlist<T>&& list) const {
        using ResultType = decltype(func(std::declval<T>()));
        linkedlist<ResultType> result;

        for (const auto& item : list) {
            result.push_back(func(item));
        }

        return result;
    }
};

template<typename Func>
auto Transform(Func func) {
    return TransformAdapter<Func>(std::move(func));
}

#endif // TRANSFORM_H