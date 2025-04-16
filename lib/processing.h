#pragma once

#include <optional>
#include <vector>
#include "linkedlist.h"
#include "filter.h"
#include "drop_nullopt.h"
#include "join.h"
#include "split.h"
#include "transform.h"
#include "write.h"
#include "dir.h"
#include "aggregate_by_key.h"
#include "out.h"
#include "openfiles.h"

template <typename Key, typename Value>
struct KV {
	Key key;
	Value value;

	using key_type = Key;
	using value_type = Value;
};

template<typename Container>
auto AsDataFlow(const Container& container) {
	using T = typename Container::value_type;

	if constexpr (std::is_same_v<T, std::stringstream>) {
		linkedlist<std::string> list;
		for (const auto& value : container) {
			list.push_back(value.str());
		}
		return std::move(list);
	} else {
		linkedlist<T> list;
		for (const auto& value : container) {
			list.push_back(value);
		}
		return std::move(list);
	}
}

struct AsVector {
	template<typename T>
	auto operator()(linkedlist<T>&& list) const {
		std::vector<T> vector;
		for (const T& value : list) {
			vector.push_back(value);
		}
		return vector;
	}
};

template<typename T>
auto operator|(linkedlist<T>&& list, AsVector as_vector) {
	return as_vector(std::move(list));
}

template<typename T>
auto operator|(linkedlist<JoinResult<T, T>>& list, AsVector as_vector) {
	return as_vactor(std::move(list));
}

template<typename T, typename Adapter>
auto operator|(linkedlist<T>&& list, Adapter&& adapter) {
	return adapter(std::move(list));
}