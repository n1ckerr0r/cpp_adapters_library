#include <ostream>
#include "linkedlist.h"

#ifndef WRITE_H
#define WRITE_H

struct WriteAdapter {
    std::ostream& out;
    std::string separator;

    WriteAdapter(std::ostream& o, char sep)
        : out(o), separator(1, sep) {}
    WriteAdapter(std::ostream& o, std::string sep)
        : out(o), separator(std::move(sep)) {}

    template<typename T>
    linkedlist<T> operator()(linkedlist<T>&& list) const {
        for (const auto& item : list) {
            out << item << separator;
        }
        return std::move(list);
    }
};

inline WriteAdapter Write(std::ostream& out, char sep) {
    return WriteAdapter(out, sep);
}

inline WriteAdapter Write(std::ostream& out, const std::string& sep) {
    return WriteAdapter(out, sep);
}

#endif //WRITE_H
