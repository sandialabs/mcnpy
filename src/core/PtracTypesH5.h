#pragma once

#include "H5CompoundDataSet_Info.h"
#include "PtracTypes.h"
#include <hdf5.h>

template <> void H5CompoundDataSet_Info<RecordLog>::initialize_compound_type() {
  compound_type = H5Tcreate(H5T_COMPOUND, sizeof(RecordLog));
  H5Tinsert(compound_type, "nps", HOFFSET(RecordLog, nps), H5T_NATIVE_INT64);
  H5Tinsert(compound_type, "node", HOFFSET(RecordLog, node), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "type", HOFFSET(RecordLog, type), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "event_array_index", HOFFSET(RecordLog, event_array_index), H5T_NATIVE_INT64);
}

template <> void H5CompoundDataSet_Info<SurfaceCrossing>::initialize_compound_type() {
  compound_type = H5Tcreate(H5T_COMPOUND, sizeof(SurfaceCrossing));
  H5Tinsert(compound_type, "x", HOFFSET(SurfaceCrossing, x), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "y", HOFFSET(SurfaceCrossing, y), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "z", HOFFSET(SurfaceCrossing, z), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "u", HOFFSET(SurfaceCrossing, u), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "v", HOFFSET(SurfaceCrossing, v), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "w", HOFFSET(SurfaceCrossing, w), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "energy", HOFFSET(SurfaceCrossing, energy), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "weight", HOFFSET(SurfaceCrossing, weight), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "time", HOFFSET(SurfaceCrossing, time), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "nps", HOFFSET(SurfaceCrossing, nps), H5T_NATIVE_INT64);
  H5Tinsert(compound_type, "node", HOFFSET(SurfaceCrossing, node), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "material_id", HOFFSET(SurfaceCrossing, material_id), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "cell_id", HOFFSET(SurfaceCrossing, cell_id), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "particle_type", HOFFSET(SurfaceCrossing, particle_type), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "num_collisions_this_branch", HOFFSET(SurfaceCrossing, num_collisions_this_branch),
      H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "surface_id", HOFFSET(SurfaceCrossing, surface_id), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "surface_normal_cosine", HOFFSET(SurfaceCrossing, surface_normal_cosine), H5T_NATIVE_DOUBLE);
}

template <> void H5CompoundDataSet_Info<Source>::initialize_compound_type() {
  compound_type = H5Tcreate(H5T_COMPOUND, sizeof(Source));
  H5Tinsert(compound_type, "x", HOFFSET(Source, x), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "y", HOFFSET(Source, y), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "z", HOFFSET(Source, z), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "u", HOFFSET(Source, u), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "v", HOFFSET(Source, v), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "w", HOFFSET(Source, w), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "energy", HOFFSET(Source, energy), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "weight", HOFFSET(Source, weight), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "time", HOFFSET(Source, time), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "nps", HOFFSET(Source, nps), H5T_NATIVE_INT64);
  H5Tinsert(compound_type, "node", HOFFSET(Source, node), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "material_id", HOFFSET(Source, material_id), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "cell_id", HOFFSET(Source, cell_id), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "particle_type", HOFFSET(Source, particle_type), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "num_collisions_this_branch", HOFFSET(Source, num_collisions_this_branch), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "source_type", HOFFSET(Source, source_type), H5T_NATIVE_INT32);
}

template <> void H5CompoundDataSet_Info<Bank>::initialize_compound_type() {
  compound_type = H5Tcreate(H5T_COMPOUND, sizeof(Bank));
  H5Tinsert(compound_type, "x", HOFFSET(Bank, x), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "y", HOFFSET(Bank, y), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "z", HOFFSET(Bank, z), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "u", HOFFSET(Bank, u), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "v", HOFFSET(Bank, v), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "w", HOFFSET(Bank, w), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "energy", HOFFSET(Bank, energy), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "weight", HOFFSET(Bank, weight), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "time", HOFFSET(Bank, time), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "nps", HOFFSET(Bank, nps), H5T_NATIVE_INT64);
  H5Tinsert(compound_type, "node", HOFFSET(Bank, node), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "material_id", HOFFSET(Bank, material_id), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "cell_id", HOFFSET(Bank, cell_id), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "particle_type", HOFFSET(Bank, particle_type), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "num_collisions_this_branch", HOFFSET(Bank, num_collisions_this_branch), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "zaid", HOFFSET(Bank, zaid), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "reaction_type", HOFFSET(Bank, reaction_type), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "bank_type", HOFFSET(Bank, bank_type), H5T_NATIVE_INT32);
}

template <> void H5CompoundDataSet_Info<Collision>::initialize_compound_type() {
  compound_type = H5Tcreate(H5T_COMPOUND, sizeof(Collision));
  H5Tinsert(compound_type, "x", HOFFSET(Collision, x), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "y", HOFFSET(Collision, y), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "z", HOFFSET(Collision, z), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "u", HOFFSET(Collision, u), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "v", HOFFSET(Collision, v), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "w", HOFFSET(Collision, w), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "energy", HOFFSET(Collision, energy), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "weight", HOFFSET(Collision, weight), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "time", HOFFSET(Collision, time), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "nps", HOFFSET(Collision, nps), H5T_NATIVE_INT64);
  H5Tinsert(compound_type, "node", HOFFSET(Collision, node), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "material_id", HOFFSET(Collision, material_id), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "cell_id", HOFFSET(Collision, cell_id), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "particle_type", HOFFSET(Collision, particle_type), H5T_NATIVE_INT32);
  H5Tinsert(
      compound_type, "num_collisions_this_branch", HOFFSET(Collision, num_collisions_this_branch), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "zaid", HOFFSET(Collision, zaid), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "reaction_type", HOFFSET(Collision, reaction_type), H5T_NATIVE_INT32);
}

template <> void H5CompoundDataSet_Info<Termination>::initialize_compound_type() {
  compound_type = H5Tcreate(H5T_COMPOUND, sizeof(Termination));
  H5Tinsert(compound_type, "x", HOFFSET(Termination, x), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "y", HOFFSET(Termination, y), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "z", HOFFSET(Termination, z), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "u", HOFFSET(Termination, u), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "v", HOFFSET(Termination, v), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "w", HOFFSET(Termination, w), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "energy", HOFFSET(Termination, energy), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "weight", HOFFSET(Termination, weight), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "time", HOFFSET(Termination, time), H5T_NATIVE_DOUBLE);
  H5Tinsert(compound_type, "nps", HOFFSET(Termination, nps), H5T_NATIVE_INT64);
  H5Tinsert(compound_type, "node", HOFFSET(Termination, node), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "material_id", HOFFSET(Termination, material_id), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "cell_id", HOFFSET(Termination, cell_id), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "particle_type", HOFFSET(Termination, particle_type), H5T_NATIVE_INT32);
  H5Tinsert(
      compound_type, "num_collsions_this_branch", HOFFSET(Termination, num_collisions_this_branch), H5T_NATIVE_INT32);
  H5Tinsert(compound_type, "termination_type", HOFFSET(Termination, termination_type), H5T_NATIVE_INT32);
}