#include "History.h"
#include "EventView.h"
#include "Graph.h"
#include "PtracTypes.h"

std::vector<EventView>::const_iterator History::begin() const { return _events.begin(); }
std::vector<EventView>::const_iterator History::end() const { return _events.end(); }

const EventView &History::get_event(size_t index) const {
  if (index > static_cast<int>(_events.size())) {
    throw std::out_of_range("Index is out of range");
  }

  return _events.at(index);
}

std::string History::print() const {
  std::string print_str;

  print_str += std::format("HISTORY (nps : {}, n_events : {})\n", _nps, n_events());

  int event_count = 1;
  for (auto &ev : _events) {
    if (event_count > 1)
      print_str += "\n";
    print_str += std::format("EVENT {} / {}\n", event_count, n_events());
    event_count++;

    if (const auto* sur = ev.as_SurfaceCrossing())
      print_str += sur->print();
    else if (const auto* src = ev.as_Source())
      print_str += src->print();
    else if (const auto* bnk = ev.as_Bank())
      print_str += bnk->print();
    else if (const auto* col = ev.as_Collision())
      print_str += col->print();
    else if (const auto* ter = ev.as_Termination())
      print_str += ter->print();
    else
      print_str += "UNKNOWN EVENT TYPE";
  }

  return print_str;
}

std::shared_ptr<Graph> History::as_graph() {
  auto graph = std::make_shared<Graph>(_nps, std::move(_events));
  return graph;
}