#pragma once
#include "mcnpy_core_export.h"

#include <format>
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "EventView.h"

class Ptrac;
struct SurfaceCrossing;
struct Source;
struct Bank;
struct Collision;
struct Termination;
class EventView; 
class Graph;

class MCNPY_CORE_EXPORT History {
public:
  const int64_t nps() const { return _nps; }
  const size_t n_events() const { return _events.size(); }
  const std::vector<EventView> &getEvents() const { return _events; }
  const EventView &get_event(size_t index) const;
  std::string print() const;

  virtual std::shared_ptr<Graph> as_graph();

  std::vector<EventView>::const_iterator begin() const;
  std::vector<EventView>::const_iterator end() const;

protected:
  History(int64_t nps) : _nps(nps) {}
  History(int64_t nps, std::vector<EventView> &&events) : _nps(nps), _events(std::move(events)) {}

  int64_t _nps;
  std::vector<EventView> _events;

  friend class Ptrac;
};