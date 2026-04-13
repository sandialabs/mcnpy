/*
    For now, I just load all the data at once.
    Fix this to a chunked setup later.
*/

#pragma once
#include "mcnpy_core_export.h"

#include <format>
#include <functional>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#include "PtracTypes.h"
#include "History.h"

class EventView;

class MCNPY_CORE_EXPORT Ptrac {
public:
  class Iterator;

  Ptrac(const std::string &filename)
      : _filename(filename) {}
  void load_data();

  const std::string &filename() const { return _filename; }
  
  const std::vector<RecordLog> &getRecordLog() const { return record_data; }
  const std::vector<SurfaceCrossing> &getSurfaceCrossing() const { return surface_data; }
  const std::vector<Source> &getSource() const { return source_data; }
  const std::vector<Bank> &getBank() const { return bank_data; }
  const std::vector<Collision> &getCollision() const { return collision_data; }
  const std::vector<Termination> &getTermination() const { return termination_data; }

  const std::vector<int64_t> &getHistoryIndices() const { return history_indices; }
  size_t max_histories() const { return history_indices.size() - 1; }

  History get_history(size_t index) const;
  EventView get_event(size_t index) const;

  Iterator begin() const;
  Iterator end() const;

private:
  const std::string _filename;

  // loaded data
  std::vector<RecordLog> record_data;
  std::vector<SurfaceCrossing> surface_data;
  std::vector<Source> source_data;
  std::vector<Bank> bank_data;
  std::vector<Collision> collision_data;
  std::vector<Termination> termination_data;

  // processed data
  std::vector<int64_t> history_indices;

  friend class History;
  void calculate_history_indices();
};

class MCNPY_CORE_EXPORT Ptrac::Iterator {
private:
  const Ptrac &parent;
  size_t index;

public:
  Iterator(const Ptrac &parent, size_t start_index = 0) : parent(parent), index(start_index) {}
  History operator*() const { return parent.get_history(index); }
  Iterator &operator++() {
    ++index;
    return *this;
  }
  bool operator==(const Iterator &other) const { return index == other.index; }
  bool operator!=(const Iterator &other) const { return index != other.index; }
};

