#include <string>
#include <sstream>
#include "linkedlist.h"

#ifndef SPLIT_H
#define SPLIT_H

struct SplitAdapter {
    std::string delimiter;

    explicit SplitAdapter(std::string delim) : delimiter(std::move(delim)) {}

    linkedlist<std::string> operator()(linkedlist<std::string>&& list) const {
        linkedlist<std::string> result;

        for (const auto& line : list) {
            std::stringstream ss(line);
            std::string item;
            while (std::getline(ss, item)) {
                size_t pos = 0;
                std::string token;
                std::string temp = item;

                while ((pos = temp.find(delimiter)) != std::string::npos) {
                    token = temp.substr(0, pos);
                    result.push_back(token);
                    temp.erase(0, pos + delimiter.length());
                }

                result.push_back(temp);
            }
        }

        return result;
    }
};

inline SplitAdapter Split(const std::string& delim) {
    return SplitAdapter(delim);
}

inline linkedlist<std::string> operator|(linkedlist<std::string>&& list, const SplitAdapter& adapter) {
    return adapter(std::move(list));
}

#endif //SPLIT_H
