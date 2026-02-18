#include <iostream>
#include "linkedlist.h"

#ifndef OUT_H
#define OUT_H

struct OutAdapter {
    std::ostream& os;

    explicit OutAdapter(std::ostream& os) : os(os) {}

    template <typename T>
    void operator()(linkedlist<T>&& data) const {
        for (const auto& value : data) {
            os << value << '\n';
        }
    }
};

inline auto Out(std::ostream& os) {
    return OutAdapter{os};
}

#endif //OUT_H
