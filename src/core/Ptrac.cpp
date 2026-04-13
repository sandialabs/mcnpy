#include "Ptrac.h"
#include "EventView.h"
#include "History.h"
#include "PtracTypesH5.h"
#include <hdf5.h>

Ptrac::Iterator Ptrac::begin() const { return Iterator(*this, 0); }
Ptrac::Iterator Ptrac::end() const { return Iterator(*this, max_histories()); }

void Ptrac::load_data() {
  // Open the HDF5 file
  hid_t file_id_h5 = H5Fopen(_filename.c_str(), H5F_ACC_RDONLY, H5P_DEFAULT);
  if (file_id_h5 < 0) {
    throw std::runtime_error(std::format("Unable to open file {}\n", _filename));
  }

  H5CompoundDataSet_Info<RecordLog> record_log("ptrack/RecordLog");
  record_log.initialize(file_id_h5);
  record_log.read_data(record_data);

  H5CompoundDataSet_Info<SurfaceCrossing> surface_crossing("ptrack/SurfaceCrossing");
  surface_crossing.initialize(file_id_h5);
  surface_crossing.read_data(surface_data);

  H5CompoundDataSet_Info<Source> source("ptrack/Source");
  source.initialize(file_id_h5);
  source.read_data(source_data);

  H5CompoundDataSet_Info<Bank> bank("ptrack/Bank");
  bank.initialize(file_id_h5);
  bank.read_data(bank_data);

  H5CompoundDataSet_Info<Collision> collision("ptrack/Collision");
  collision.initialize(file_id_h5);
  collision.read_data(collision_data);

  H5CompoundDataSet_Info<Termination> termination("ptrack/Termination");
  termination.initialize(file_id_h5);
  termination.read_data(termination_data);

  calculate_history_indices();
}

void Ptrac::calculate_history_indices() {
  history_indices.clear();
  history_indices.push_back(0);

  for (size_t i = 1; i < record_data.size(); ++i) {
    if (record_data[i].nps != record_data[i - 1].nps) {
      history_indices.push_back(i);
    }
  }

  history_indices.push_back(record_data.size() - 1);
}

EventView Ptrac::get_event(size_t index) const {
  if (index < 0 || index >= record_data.size())
    throw std::out_of_range(std::format("index {} is out of range (max = {})", index, record_data.size() - 1));

  auto record = record_data[index];
  auto i = record.event_array_index;
  if (record.type == EventType::SUR)
    return EventView((SurfaceCrossing *)&surface_data[i]);
  else if (record.type == EventType::SRC)
    return EventView((Source *)&source_data[i]);
  else if (record.type == EventType::BNK)
    return EventView((Bank *)&bank_data[i]);
  else if (record.type == EventType::COL)
    return EventView((Collision *)&collision_data[i]);
  else if (record.type == EventType::TER)
    return EventView((Termination *)&termination_data[i]);

  return EventView();
}

History Ptrac::get_history(size_t index) const {
  auto start_index = history_indices[index];
  auto end_index = history_indices[index + 1] - 1;

  auto nps = record_data[start_index].nps;

  History hist(nps);

  for (size_t i = start_index; i <= end_index; i++) {
    auto ev = get_event(i);
    hist._events.push_back(ev);
  }

  return hist;
}