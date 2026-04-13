#pragma once
#include "mcnpy_core_export.h"

#include <stdexcept>
#include <tuple>
#include <vector>

#include "EventView.h"
#include "History.h"
#include "PtracTypes.h"

inline bool is_close(double a, double b, double relTolerance = 1e-9, double absTolerance = 1e-9) {
  // Compute the absolute difference
  double diff = std::fabs(a - b);

  // Check if the difference is within absolute tolerance or relative tolerance
  return diff <= absTolerance || diff <= relTolerance * std::max(std::fabs(a), std::fabs(b));
}

using GraphItem = std::tuple<EventView, int, std::vector<size_t>>;

// Define a generic iterator for three vectors
class MCNPY_CORE_EXPORT GraphIterator {
private:
  const std::vector<EventView> &events;
  const std::vector<std::vector<size_t>> &child_map;
  const std::vector<int> &parent_map; // -1 = no parent
  size_t index;

public:
  // Constructor
  GraphIterator(const std::vector<EventView> &events, const std::vector<int> &parent_map,
      const std::vector<std::vector<size_t>> &child_map, size_t idx)
      : events(events), parent_map(parent_map), child_map(child_map), index(idx) {}

  // Dereference operator: returns a tuple of elements from the three vectors
  GraphItem operator*() const { return {events[index], parent_map[index], child_map[index]}; }

  // Increment operator: advances the iterator
  GraphIterator &operator++() {
    ++index;
    return *this;
  }

  // Equality operator: checks if two iterators are equal
  bool operator==(const GraphIterator &other) const { return index == other.index; }

  // Inequality operator: checks if two iterators are not equal
  bool operator!=(const GraphIterator &other) const { return !(*this == other); }
};

class Graph : public History {
public:
  inline Graph(int64_t nps, std::vector<EventView> &&events)
      : History(nps, std::move(events)), parent_map(_events.size(), -1), child_map(_events.size()) {}

  void add_edge(size_t parent, size_t child) {
    if (parent >= _events.size() || child >= _events.size()) {
      throw std::invalid_argument("Invalid node index");
    }
    parent_map[child] = (int)parent;
    child_map[parent].push_back(child);
  }

  int get_index_parent(size_t index) const {
    if (index >= child_map.size()) {
      throw std::out_of_range("Index out of range");
    }
    return parent_map[index];
  }

  const std::vector<size_t> &get_index_children(size_t index) const {
    if (index >= child_map.size()) {
      throw std::out_of_range("Index out of range");
    }
    return child_map[index];
  }

  const GraphItem get(size_t index) const {
    if (index >= child_map.size()) {
      throw std::out_of_range("Index out of range");
    }

    return {_events[index], parent_map[index], child_map[index]};
  }

  const std::vector<int> &get_parents() const { return parent_map; }

  void reset();
  void parse_events();

  // Begin and end methods for iteration
  GraphIterator begin() const { return GraphIterator(_events, parent_map, child_map, 0); }
  GraphIterator end() const { return GraphIterator(_events, parent_map, child_map, _events.size()); }

private:
  std::vector<int> parent_map; // -1 = no parent
  std::vector<std::vector<size_t>> child_map;
};

inline void Graph::reset() {
  parent_map.clear();
  parent_map.resize(_events.size(), -1);

  child_map.clear();
  child_map.resize(_events.size());
}

inline void Graph::parse_events() {

  std::vector<size_t> bank_event_indices;

  // separate out bank events
  for (size_t i = 0; i < _events.size(); i++) {
    if (_events[i].is_Bank()) {
      bank_event_indices.push_back(i);
    }
  }

  for (size_t i = 0; i < (_events.size() - 1); i++) {
    auto first_event = _events[i];
    auto second_event = _events[i+1];

    if (first_event.is_Termination()) {
      continue;
    }
    if (second_event.is_Source()) {
      continue;
    }
    if (second_event.is_Bank()) {
      continue;
    }

    add_edge(i, i + 1);
  }

  for (auto bi : bank_event_indices) {
    auto bank_event = _events[bi].as_Bank();

    if (!bank_event)
      throw std::runtime_error("Bank event vector does not contain bank event.");

    for (size_t i = 0; i < _events.size(); i++) {

      if (bi == i)
        continue;

      if (auto e = _events[i].as_Collision()) {
        if (is_close(e->x, bank_event->x) && is_close(e->y, bank_event->y) && is_close(e->z, bank_event->z))
          add_edge(i, bi);
      }
      if (auto e = _events[i].as_Source()) {
        if (is_close(e->x, bank_event->x) && is_close(e->y, bank_event->y) && is_close(e->z, bank_event->z))
          add_edge(i, bi);
      } else if (auto e = _events[i].as_Termination()) {
        if (is_close(e->x, bank_event->x) && is_close(e->y, bank_event->y) && is_close(e->z, bank_event->z))
          add_edge(i, bi);
      }
    }
  }
}