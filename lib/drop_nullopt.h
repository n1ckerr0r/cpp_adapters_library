#include <iostream>
#include "linkedlist.h"

#ifndef DROP_NULLOPT_H
#define DROP_NULLOPT_H

struct DropNullopt {
    template<typename T>
    auto operator()(linkedlist<T>&& list) const {
        for (auto it = list.begin(); it != list.end(); ) {
            auto& value = *it;
            if constexpr (requires { value.has_value(); }) {
                if (!value.has_value()) {
                    auto to_erase = it++;
                    list.erase(to_erase);
                    continue;
                }
            }
            ++it;
        }
        return std::move(list);
    }
};

#endif //DROP_NULLOPT_H
