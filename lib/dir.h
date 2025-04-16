#include <iostream>
#include <filesystem>
#include "linkedlist.h"

#ifndef DIR_H
#define DIR_H

struct DirAdapter {
    std::filesystem::path path;
    bool recursive;

    DirAdapter(const std::filesystem::path& path, bool recursive = false)
        : path(path), recursive(recursive) {}

    auto operator()() const {
        linkedlist<std::filesystem::path> result;
        if (recursive) {
            for (const auto& entry : std::filesystem::recursive_directory_iterator(path)) {
                if (entry.is_regular_file()) {
                    result.push_back(entry.path().string());
                }
            }
        } else {
            for (const auto& entry : std::filesystem::directory_iterator(path)) {
                if (entry.is_regular_file()) {
                    result.push_back(entry.path().string());
                }
            }
        }
        return result;
    }
};

inline auto Dir(const std::filesystem::path& path, bool recursive = false) {
    return DirAdapter{path, recursive};
}

template<typename Adapter, typename T,
         typename Result = decltype(std::declval<Adapter>()())>
auto operator|(Adapter&& adapter, T&& next) {
    return std::forward<T>(next)(std::forward<Adapter>(adapter)());
}

#endif // DIR_H



