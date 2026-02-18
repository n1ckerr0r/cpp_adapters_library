#include <fstream>
#include <sstream>
#include <filesystem>

#ifndef OPENFILES_H
#define OPENFILES_H


struct OpenFilesAdapter {
    linkedlist<std::filesystem::path> paths;

    explicit OpenFilesAdapter(linkedlist<std::filesystem::path> paths)
        : paths(std::move(paths)) {}

    linkedlist<std::string> operator()() const {
        linkedlist<std::string> result;
        for (const auto& path : paths) {
            std::ifstream file(path);
            if (!file.is_open()) continue;

            std::stringstream buffer;
            buffer << file.rdbuf();
            result.push_back(buffer.str());
        }
        return result;
    }
};

inline auto OpenFiles() {
    return [](linkedlist<std::filesystem::path>&& paths) {
        return OpenFilesAdapter(std::move(paths))();
    };
}

#endif //OPENFILES_H
