#pragma once
#include "mcnpy_core_export.h"

#include "PtracTypes.h"

class History;
class Ptrac;

class MCNPY_CORE_EXPORT EventView {
public:
  bool is_SurfaceCrossing() const {
    if (type == EventType::SUR && SUR)
      return true;

    return false;
  }

  bool is_Source() const {
    if (type == EventType::SRC && SRC)
      return true;

    return false;
  }

  bool is_Bank() const {
    if (type == EventType::BNK && BNK)
      return true;

    return false;
  }

  bool is_Collision() const {
    if (type == EventType::COL && COL)
      return true;

    return false;
  }

  bool is_Termination() const {
    if (type == EventType::TER && TER)
      return true;

    return false;
  }

  const SurfaceCrossing *as_SurfaceCrossing() const { return SUR; }
  const Source *as_Source() const { return SRC; }
  const Bank *as_Bank() const { return BNK; }
  const Collision *as_Collision() const { return COL; }
  const Termination *as_Termination() const { return TER; }
  EventType get_type() const { return type; }

private:
  const SurfaceCrossing *SUR = nullptr;
  const Source *SRC = nullptr;
  const Bank *BNK = nullptr;
  const Collision *COL = nullptr;
  const Termination *TER = nullptr;

  EventType type = EventType::UNK;

  EventView(SurfaceCrossing *e) : SUR(e), type(EventType::SUR) {}
  EventView(Source *e) : SRC(e), type(EventType::SRC) {}
  EventView(Bank *e) : BNK(e), type(EventType::BNK) {}
  EventView(Collision *e) : COL(e), type(EventType::COL) {}
  EventView(Termination *e) : TER(e), type(EventType::TER) {}
  EventView() {}

  friend History;
  friend Ptrac;
};