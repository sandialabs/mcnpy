#pragma once
#include "mcnpy_core_export.h"

#include <stdint.h> // For fixed-width integer types

#include <format>
#include <map>
#include <string>
#include <variant>

// Define the lambda function
inline auto _print_var = [](const std::string &var_name, const auto &value, int n_spaces) {
  return std::format("{:>{}}{} : {}", "", n_spaces, var_name, value);
};

// Define a macro to simplify usage
#define PRINT_VAR(var, spaces) _print_var(#var, var, spaces)
#define PRINT_ENUM32(enum_var, enum_map, spaces)                                                                       \
  std::format("{:>{}}{} : {} ({})", "", spaces, #enum_var, static_cast<int32_t>(enum_var), enum_map.at(enum_var))
#define PRINT_STR(str, spaces) std::format("{:>{}}{}", "", spaces, str)

// Generic function to get the name of an enum entry
template <typename EnumType> std::string getEnumName(EnumType value, const std::map<EnumType, std::string> &enumMap) {
  auto it = enumMap.find(value);
  if (it != enumMap.end()) {
    return it->second; // Return the associated name
  }
  return "UNKNOWN"; // Return "UNKNOWN" if the value is not found
}

inline std::string MT_string(int mt) {
  switch (mt) {
  case 1:
    return "(n,total)";
  case 2:
    return "(z,z_0)";
  case 3:
    return "(z,nonelastic)";
  case 4:
    return "(z,n)";
  case 5:
    return "(z,anything)";
  case 10:
    return "(z,continuum)";
  case 27:
    return "(z,abs)";
  case 101:
    return "(z,disap)";
  case 11:
    return "(z,2nd)";
  case 16:
    return "(z,2n)";
  case 17:
    return "(z,3n)";
  case 18:
    return "(z,fission)";
  case 19:
    return "(z,f)";
  case 20:
    return "(z,nf)";
  case 21:
    return "(z,2nf)";
  case 22:
    return "(z,na)";
  case 23:
    return "(z,n3a)";
  case 24:
    return "(z,2na)";
  case 25:
    return "(z,3na)";
  case 28:
    return "(z,np)";
  case 29:
    return "(z,n2a)";
  case 30:
    return "(z,2n2a)";
  case 32:
    return "(z,nd)";
  case 33:
    return "(z,nt)";
  case 34:
    return "(z,n 3^He)";
  case 35:
    return "(z,nd2a)";
  case 36:
    return "(z,nt2a)";
  case 37:
    return "(z,4n)";
  case 38:
    return "(z,3nf)";
  case 41:
    return "(z,2np)";
  case 42:
    return "(z,3np)";
  case 44:
    return "(z,n2p)";
  case 45:
    return "(z,npa)";
  case 91:
    return "(z,n_c)";
  case 102:
    return "(z,gamma)";
  case 103:
    return "(z,p)";
  case 104:
    return "(z,d)";
  case 105:
    return "(z,t)";
  case 106:
    return "(z,3^He)";
  case 107:
    return "(z,a)";
  case 108:
    return "(z,2a)";
  case 109:
    return "(z,3a)";
  case 111:
    return "(z,2p)";
  case 112:
    return "(z,pa)";
  case 113:
    return "(z,t2a)";
  case 114:
    return "(z,d2a)";
  case 115:
    return "(z,pd)";
  case 116:
    return "(z,pt)";
  case 117:
    return "(z,da)";
  case 649:
    return "(z,p_c)";
  case 699:
    return "(z,d_c)";
  case 749:
    return "(z,t_c)";
  case 799:
    return "(z,3^He_c)";
  case 849:
    return "(z,a_c)";
  }

  if ((50 <= mt) && (mt <= 90)) {
    return std::format("(z,n_{})", mt - 50);
  } else if ((600 <= mt) && (mt <= 648)) {
    return std::format("(z,p_{})", mt - 600);
  } else if ((650 <= mt) && (mt <= 698)) {
    return std::format("(z,d_{})", mt - 650);
  } else if ((700 <= mt) && (mt <= 748)) {
    return std::format("(z,t_{})", mt - 700);
  } else if ((800 <= mt) && (mt <= 848)) {
    return std::format("(z,a_{})", mt - 800);
  }

  return "UNKNOWN";
}

enum class EventType : int32_t { SRC = 1000, BNK = 2000, SUR = 3000, COL = 4000, TER = 5000, LST = 9000, UNK = -1 };

inline const std::map<EventType, std::string> EventTypeNames = {{EventType::SRC, "SRC"}, {EventType::BNK, "BNK"},
    {EventType::SUR, "SUR"}, {EventType::COL, "COL"}, {EventType::TER, "TER"}, {EventType::LST, "LST"}};

MCNPY_CORE_EXPORT struct RecordLog {
  int64_t nps;               // 64-bit integer
  int32_t node;              // 32-bit integer
  EventType type;            // Enum stored as a 32-bit integer
  int64_t event_array_index; // 64-bit integer

  std::string print(unsigned int n_spaces = 0) {
    std::string print_str;
    print_str += PRINT_STR("RecordLog", n_spaces) + "\n";
    print_str += PRINT_VAR(nps, n_spaces) + "\n";
    print_str += PRINT_VAR(node, n_spaces) + "\n";
    print_str += PRINT_ENUM32(type, EventTypeNames, n_spaces) + "\n";
    print_str += PRINT_VAR(event_array_index, n_spaces);
    return print_str;
  }
};

enum class ParticleType : int32_t {
  HEAVY_ION = 37,
  K_MINUS = 36,
  PI_MINUS = 35,
  ALPHA = 34,
  HELION = 33,
  TRITON = 32,
  DEUTERON = 31,
  AOMEGA_MINUS = 30,
  XI_PLUS = 29,
  AXI0 = 28,
  ASIGMA_MINUS = 27,
  ASIGMA_PLUS = 26,
  ALAMBDA0 = 25,
  K0_LONG = 24,
  K0_SHORT = 23,
  K_PLUS = 22,
  PI_ZERO = 21,
  PI_PLUS = 20,
  APROTON = 19,
  ANU_M = 18,
  ANU_E = 17,
  MU_PLUS = 16,
  SIGMA_ZERO = -1,
  OMEGA_MINUS = 15,
  ASIGMA_ZERO = -2,
  XI_MINUS = 14,
  PIDROGEN = -3,
  XI0 = 13,
  SIGMA_MINUS = 12,
  SIGMA_PLUS = 11,
  LAMBDA0 = 10,
  PROTON = 9,
  POSITRON = 8,
  NU_M = 7,
  NU_E = 6,
  ANEUTRON = 5,
  MU_MINUS = 4,
  ELECTRON = 3,
  PHOTON = 2,
  NEUTRON = 1
};

inline const std::map<ParticleType, std::string> ParticleTypeNames = {{ParticleType::HEAVY_ION, "HEAVY_ION"},
    {ParticleType::K_MINUS, "K_MINUS"}, {ParticleType::PI_MINUS, "PI_MINUS"}, {ParticleType::ALPHA, "ALPHA"},
    {ParticleType::HELION, "HELION"}, {ParticleType::TRITON, "TRITON"}, {ParticleType::DEUTERON, "DEUTERON"},
    {ParticleType::AOMEGA_MINUS, "AOMEGA_MINUS"}, {ParticleType::XI_PLUS, "XI_PLUS"}, {ParticleType::AXI0, "AXI0"},
    {ParticleType::ASIGMA_MINUS, "ASIGMA_MINUS"}, {ParticleType::ASIGMA_PLUS, "ASIGMA_PLUS"},
    {ParticleType::ALAMBDA0, "ALAMBDA0"}, {ParticleType::K0_LONG, "K0_LONG"}, {ParticleType::K0_SHORT, "K0_SHORT"},
    {ParticleType::K_PLUS, "K_PLUS"}, {ParticleType::PI_ZERO, "PI_ZERO"}, {ParticleType::PI_PLUS, "PI_PLUS"},
    {ParticleType::APROTON, "APROTON"}, {ParticleType::ANU_M, "ANU_M"}, {ParticleType::ANU_E, "ANU_E"},
    {ParticleType::MU_PLUS, "MU_PLUS"}, {ParticleType::SIGMA_ZERO, "SIGMA_ZERO"},
    {ParticleType::OMEGA_MINUS, "OMEGA_MINUS"}, {ParticleType::ASIGMA_ZERO, "ASIGMA_ZERO"},
    {ParticleType::XI_MINUS, "XI_MINUS"}, {ParticleType::PIDROGEN, "PIDROGEN"}, {ParticleType::XI0, "XI0"},
    {ParticleType::SIGMA_MINUS, "SIGMA_MINUS"}, {ParticleType::SIGMA_PLUS, "SIGMA_PLUS"},
    {ParticleType::LAMBDA0, "LAMBDA0"}, {ParticleType::PROTON, "PROTON"}, {ParticleType::POSITRON, "POSITRON"},
    {ParticleType::NU_M, "NU_M"}, {ParticleType::NU_E, "NU_E"}, {ParticleType::ANEUTRON, "ANEUTRON"},
    {ParticleType::MU_MINUS, "MU_MINUS"}, {ParticleType::ELECTRON, "ELECTRON"}, {ParticleType::PHOTON, "PHOTON"},
    {ParticleType::NEUTRON, "NEUTRON"}};

MCNPY_CORE_EXPORT struct SurfaceCrossing {
  static const EventType type = EventType::SUR;

  double x;
  double y;
  double z;
  double u;
  double v;
  double w;
  double energy;
  double weight;
  double time;
  int64_t nps;
  int32_t node;
  int32_t material_id;
  int32_t cell_id;
  ParticleType particle_type;
  int32_t num_collisions_this_branch;
  double surface_id;
  double surface_normal_cosine;

  std::string print(unsigned int n_spaces = 0) const {
    std::string print_str;
    print_str += PRINT_STR("Type : SurfaceCrossing", n_spaces) + "\n";
    print_str += PRINT_VAR(x, n_spaces) + "\n";
    print_str += PRINT_VAR(y, n_spaces) + "\n";
    print_str += PRINT_VAR(z, n_spaces) + "\n";
    print_str += PRINT_VAR(u, n_spaces) + "\n";
    print_str += PRINT_VAR(v, n_spaces) + "\n";
    print_str += PRINT_VAR(w, n_spaces) + "\n";
    print_str += PRINT_VAR(energy, n_spaces) + "\n";
    print_str += PRINT_VAR(weight, n_spaces) + "\n";
    print_str += PRINT_VAR(time, n_spaces) + "\n";
    print_str += PRINT_VAR(nps, n_spaces) + "\n";
    print_str += PRINT_VAR(node, n_spaces) + "\n";
    print_str += PRINT_VAR(material_id, n_spaces) + "\n";
    print_str += PRINT_VAR(cell_id, n_spaces) + "\n";
    print_str += PRINT_ENUM32(particle_type, ParticleTypeNames, n_spaces) + "\n";
    print_str += PRINT_VAR(num_collisions_this_branch, n_spaces) + "\n";
    print_str += PRINT_VAR(surface_id, n_spaces) + "\n";
    print_str += PRINT_VAR(surface_normal_cosine, n_spaces) + "\n";
    return print_str;
  }
};

enum class SourceType : int32_t { USER_DEFINED_SOURCE = 0, SSR_SOURCE = 6, SDEF_SOURCE = 40, KCODE_SOURCE = 71 };

inline const std::map<SourceType, std::string> SourceTypeNames = {
    {SourceType::USER_DEFINED_SOURCE, "USER_DEFINED_SOURCE"}, {SourceType::SSR_SOURCE, "SSR_SOURCE"},
    {SourceType::SDEF_SOURCE, "SDEF_SOURCE"}, {SourceType::KCODE_SOURCE, "KCODE_SOURCE"}};

MCNPY_CORE_EXPORT struct Source {
  static const EventType type = EventType::SRC;

  double x;
  double y;
  double z;
  double u;
  double v;
  double w;
  double energy;
  double weight;
  double time;
  int64_t nps;
  int32_t node;
  int32_t material_id;
  int32_t cell_id;
  ParticleType particle_type;
  int32_t num_collisions_this_branch;
  SourceType source_type;

  std::string print(unsigned int n_spaces = 0) const {
    std::string print_str;
    print_str += PRINT_STR("Type : Source", n_spaces) + "\n";
    print_str += PRINT_VAR(x, n_spaces) + "\n";
    print_str += PRINT_VAR(y, n_spaces) + "\n";
    print_str += PRINT_VAR(z, n_spaces) + "\n";
    print_str += PRINT_VAR(u, n_spaces) + "\n";
    print_str += PRINT_VAR(v, n_spaces) + "\n";
    print_str += PRINT_VAR(w, n_spaces) + "\n";
    print_str += PRINT_VAR(energy, n_spaces) + "\n";
    print_str += PRINT_VAR(weight, n_spaces) + "\n";
    print_str += PRINT_VAR(time, n_spaces) + "\n";
    print_str += PRINT_VAR(nps, n_spaces) + "\n";
    print_str += PRINT_VAR(node, n_spaces) + "\n";
    print_str += PRINT_VAR(material_id, n_spaces) + "\n";
    print_str += PRINT_VAR(cell_id, n_spaces) + "\n";
    print_str += PRINT_ENUM32(particle_type, ParticleTypeNames, n_spaces) + "\n";
    print_str += PRINT_VAR(num_collisions_this_branch, n_spaces) + "\n";
    print_str += PRINT_ENUM32(source_type, SourceTypeNames, n_spaces) + "\n";
    return print_str;
  }
};

enum class BankType : int32_t {
  BNK_DXT_TRACK = 1,
  BNK_ERG_TME_SPLIT = 2,
  BNK_WWS_SPLIT = 3,
  BNK_WWC_SPLIT = 4,
  BNK_UNC_TRACK = 5,
  BNK_IMP_SPLIT = 6,
  BNK_N_XN_F = 7,
  BNK_N_XG = 8,
  BNK_FLUORESCENCE = 9,
  BNK_ANNIHILATION = 10,
  BNK_PHOTO_ELECTRON = 11,
  BNK_COMPT_ELECTRON = 12,
  BNK_PAIR_ELECTRON = 13,
  BNK_AUGER_ELECTRON = 14,
  BNK_PAIR_POSITRON = 15,
  BNK_BREMSSTRAHLUNG = 16,
  BNK_KNOCK_ON = 17,
  BNK_K_X_RAY = 18,
  BNK_N_XG_MG = 19,
  BNK_N_XF_MG = 20,
  BNK_N_XN_MG = 21,
  BNK_G_XG_MG = 22,
  BNK_ADJ_SPLIT = 23,
  BNK_WWT_SPLIT = 24,
  BNK_PHOTONUCLEAR = 25,
  BNK_DECAY = 26,
  BNK_NUCLEAR_INT = 27,
  BNK_RECOIL = 28,
  BNK_DXTRAN_ANNIHIL = 29,
  BNK_N_CHARGED_PART = 30,
  BNK_H_CHARGED_PART = 31,
  BNK_N_TO_TABULAR = 32,
  BNK_MODEL_UPDAT1 = 33,
  BNK_MODEL_UPDATE = 34,
  BNK_DELAYED_NEUTRON = 35,
  BNK_DELAYED_PHOTON = 36,
  BNK_DELAYED_BETA = 37,
  BNK_DELAYED_ALPHA = 38,
  BNK_DELAYED_POSITRN = 39,
  BNK_SPON_FISS = 40,
  BNK_SURF_SRC = 41
};

inline const std::map<BankType, std::string> BankTypeNames = {{BankType::BNK_DXT_TRACK, "BNK_DXT_TRACK"},
    {BankType::BNK_ERG_TME_SPLIT, "BNK_ERG_TME_SPLIT"}, {BankType::BNK_WWS_SPLIT, "BNK_WWS_SPLIT"},
    {BankType::BNK_WWC_SPLIT, "BNK_WWC_SPLIT"}, {BankType::BNK_UNC_TRACK, "BNK_UNC_TRACK"},
    {BankType::BNK_IMP_SPLIT, "BNK_IMP_SPLIT"}, {BankType::BNK_N_XN_F, "BNK_N_XN_F"}, {BankType::BNK_N_XG, "BNK_N_XG"},
    {BankType::BNK_FLUORESCENCE, "BNK_FLUORESCENCE"}, {BankType::BNK_ANNIHILATION, "BNK_ANNIHILATION"},
    {BankType::BNK_PHOTO_ELECTRON, "BNK_PHOTO_ELECTRON"}, {BankType::BNK_COMPT_ELECTRON, "BNK_COMPT_ELECTRON"},
    {BankType::BNK_PAIR_ELECTRON, "BNK_PAIR_ELECTRON"}, {BankType::BNK_AUGER_ELECTRON, "BNK_AUGER_ELECTRON"},
    {BankType::BNK_PAIR_POSITRON, "BNK_PAIR_POSITRON"}, {BankType::BNK_BREMSSTRAHLUNG, "BNK_BREMSSTRAHLUNG"},
    {BankType::BNK_KNOCK_ON, "BNK_KNOCK_ON"}, {BankType::BNK_K_X_RAY, "BNK_K_X_RAY"},
    {BankType::BNK_N_XG_MG, "BNK_N_XG_MG"}, {BankType::BNK_N_XF_MG, "BNK_N_XF_MG"},
    {BankType::BNK_N_XN_MG, "BNK_N_XN_MG"}, {BankType::BNK_G_XG_MG, "BNK_G_XG_MG"},
    {BankType::BNK_ADJ_SPLIT, "BNK_ADJ_SPLIT"}, {BankType::BNK_WWT_SPLIT, "BNK_WWT_SPLIT"},
    {BankType::BNK_PHOTONUCLEAR, "BNK_PHOTONUCLEAR"}, {BankType::BNK_DECAY, "BNK_DECAY"},
    {BankType::BNK_NUCLEAR_INT, "BNK_NUCLEAR_INT"}, {BankType::BNK_RECOIL, "BNK_RECOIL"},
    {BankType::BNK_DXTRAN_ANNIHIL, "BNK_DXTRAN_ANNIHIL"}, {BankType::BNK_N_CHARGED_PART, "BNK_N_CHARGED_PART"},
    {BankType::BNK_H_CHARGED_PART, "BNK_H_CHARGED_PART"}, {BankType::BNK_N_TO_TABULAR, "BNK_N_TO_TABULAR"},
    {BankType::BNK_MODEL_UPDAT1, "BNK_MODEL_UPDAT1"}, {BankType::BNK_MODEL_UPDATE, "BNK_MODEL_UPDATE"},
    {BankType::BNK_DELAYED_NEUTRON, "BNK_DELAYED_NEUTRON"}, {BankType::BNK_DELAYED_PHOTON, "BNK_DELAYED_PHOTON"},
    {BankType::BNK_DELAYED_BETA, "BNK_DELAYED_BETA"}, {BankType::BNK_DELAYED_ALPHA, "BNK_DELAYED_ALPHA"},
    {BankType::BNK_DELAYED_POSITRN, "BNK_DELAYED_POSITRN"}, {BankType::BNK_SPON_FISS, "BNK_SPON_FISS"},
    {BankType::BNK_SURF_SRC, "BNK_SURF_SRC"}};

MCNPY_CORE_EXPORT struct Bank {
  static const EventType type = EventType::BNK;

  double x;
  double y;
  double z;
  double u;
  double v;
  double w;
  double energy;
  double weight;
  double time;
  int64_t nps;
  int32_t node;
  int32_t material_id;
  int32_t cell_id;
  ParticleType particle_type;
  int32_t num_collisions_this_branch;
  int32_t zaid;
  int32_t reaction_type;
  BankType bank_type;

  // Bank reaction types by particle
  enum class Neutron { INELASTIC_SAB, ELASTIC_SAB, ELASTIC_INELASTIC_SCATTER, ENDF_MT, CORRESPONDING_COLLISION };
  enum class Photon {
    INCOHERENT_SCATTER,
    COHERENT_SCATTER,
    FLUORESCENCE_SINGLE,
    FLUORESCENCE_DOUBLE,
    PAIR_PRODUCTION,
    CORRESPONDING_COLLISION
  };

  using ReactionType = std::variant<const Neutron, const Photon>;

  static const std::map<Neutron, std::string> NeutronNames;
  static const std::map<Photon, std::string> PhotonNames;

  ReactionType reaction_type_enum() const {
    if (particle_type == ParticleType::NEUTRON) {
      if (reaction_type == 1)
        return Neutron::INELASTIC_SAB;
      if (reaction_type == 2)
        return Neutron::ELASTIC_SAB;
      if (reaction_type == -99)
        return Neutron::ELASTIC_INELASTIC_SCATTER;
      if (reaction_type > 5)
        return Neutron::ENDF_MT;
      return Neutron::CORRESPONDING_COLLISION;
    } else if (particle_type == ParticleType::PHOTON) {
      if (reaction_type == 1)
        return Photon::INCOHERENT_SCATTER;
      if (reaction_type == 2)
        return Photon::COHERENT_SCATTER;
      if (reaction_type == 3)
        return Photon::FLUORESCENCE_SINGLE;
      if (reaction_type == 4)
        return Photon::FLUORESCENCE_DOUBLE;
      if (reaction_type == 5)
        return Photon::PAIR_PRODUCTION;
      return Photon::CORRESPONDING_COLLISION;
    }

    throw std::invalid_argument("Particle type does not have reaction.");
  }

  std::string reaction_type_as_string() const {
    std::string s;

    auto rxn_enum = reaction_type_enum();

    if (std::holds_alternative<const Neutron>(rxn_enum)) {
      auto n = std::get<const Neutron>(rxn_enum);
      s += "NEUTRON:";
      if (n == Neutron::ENDF_MT)
        s += "ENDF_MT_" + MT_string(reaction_type);
      else
        s += getEnumName<Neutron>(n, NeutronNames);
    } else {
      auto p = std::get<const Photon>(rxn_enum);
      s += "PHOTON:" + getEnumName<Photon>(p, PhotonNames);
    }

    return s;
  }

  std::string print(unsigned int n_spaces = 0) const {
    std::string print_str;
    print_str += PRINT_STR("Type : Bank", n_spaces) + "\n";
    print_str += PRINT_VAR(x, n_spaces) + "\n";
    print_str += PRINT_VAR(y, n_spaces) + "\n";
    print_str += PRINT_VAR(z, n_spaces) + "\n";
    print_str += PRINT_VAR(u, n_spaces) + "\n";
    print_str += PRINT_VAR(v, n_spaces) + "\n";
    print_str += PRINT_VAR(w, n_spaces) + "\n";
    print_str += PRINT_VAR(energy, n_spaces) + "\n";
    print_str += PRINT_VAR(weight, n_spaces) + "\n";
    print_str += PRINT_VAR(time, n_spaces) + "\n";
    print_str += PRINT_VAR(nps, n_spaces) + "\n";
    print_str += PRINT_VAR(node, n_spaces) + "\n";
    print_str += PRINT_VAR(material_id, n_spaces) + "\n";
    print_str += PRINT_VAR(cell_id, n_spaces) + "\n";
    print_str += PRINT_ENUM32(particle_type, ParticleTypeNames, n_spaces) + "\n";
    print_str += PRINT_VAR(num_collisions_this_branch, n_spaces) + "\n";
    print_str += PRINT_VAR(zaid, n_spaces) + "\n";
    print_str += PRINT_STR("reaction_type : " + reaction_type_as_string(), n_spaces) + "\n";
    print_str += PRINT_ENUM32(bank_type, BankTypeNames, n_spaces) + "\n";
    return print_str;
  }
};

MCNPY_CORE_EXPORT struct Collision {
  static const EventType type = EventType::COL;

  double x;
  double y;
  double z;
  double u;
  double v;
  double w;
  double energy;
  double weight;
  double time;
  int64_t nps;
  int32_t node;
  int32_t material_id;
  int32_t cell_id;
  ParticleType particle_type;
  int32_t num_collisions_this_branch;
  int32_t zaid;
  int32_t reaction_type;

  // Collision reaction types by particle
  enum class Neutron { INELASTIC_SAB, ELASTIC_SAB, ENDF_MT };
  enum class Photon {
    INCOHERENT_SCATTER,
    COHERENT_SCATTER,
    FLUORESCENCE,
    PAIR_PRODUCTION,
  };

  using ReactionType = std::variant<const Neutron, const Photon>;

  static const std::map<Neutron, std::string> NeutronNames;
  static const std::map<Photon, std::string> PhotonNames;

  ReactionType reaction_type_enum() const {
    if (particle_type == ParticleType::NEUTRON) {
      if (reaction_type == 4)
        return Neutron::INELASTIC_SAB;
      if (reaction_type == -2)
        return Neutron::ELASTIC_SAB;
      if (reaction_type > 0)
        return Neutron::ENDF_MT;
    } else if (particle_type == ParticleType::PHOTON) {
      if (reaction_type == -1)
        return Photon::INCOHERENT_SCATTER;
      if (reaction_type == -2)
        return Photon::COHERENT_SCATTER;
      if (reaction_type == -3)
        return Photon::FLUORESCENCE;
      if (reaction_type == -4)
        return Photon::PAIR_PRODUCTION;
    }

    throw std::invalid_argument("Particle type does not have reaction.");
  }

  std::string reaction_type_as_string() const {
    std::string s;

    auto rxn_enum = reaction_type_enum();

    if (std::holds_alternative<const Neutron>(rxn_enum)) {
      auto n = std::get<const Neutron>(rxn_enum);
      s += "NEUTRON:";
      if (n == Neutron::ENDF_MT)
        s += "ENDF_MT_" + MT_string(reaction_type);
      else
        s += getEnumName<Neutron>(n, NeutronNames);
    } else {
      auto p = std::get<const Photon>(rxn_enum);
      s += "PHOTON:" + getEnumName<Photon>(p, PhotonNames);
    }

    return s;
  }

  std::string print(unsigned int n_spaces = 0) const {
    std::string print_str;
    print_str += PRINT_STR("Type : Collision", n_spaces) + "\n";
    print_str += PRINT_VAR(x, n_spaces) + "\n";
    print_str += PRINT_VAR(y, n_spaces) + "\n";
    print_str += PRINT_VAR(z, n_spaces) + "\n";
    print_str += PRINT_VAR(u, n_spaces) + "\n";
    print_str += PRINT_VAR(v, n_spaces) + "\n";
    print_str += PRINT_VAR(w, n_spaces) + "\n";
    print_str += PRINT_VAR(energy, n_spaces) + "\n";
    print_str += PRINT_VAR(weight, n_spaces) + "\n";
    print_str += PRINT_VAR(time, n_spaces) + "\n";
    print_str += PRINT_VAR(nps, n_spaces) + "\n";
    print_str += PRINT_VAR(node, n_spaces) + "\n";
    print_str += PRINT_VAR(material_id, n_spaces) + "\n";
    print_str += PRINT_VAR(cell_id, n_spaces) + "\n";
    print_str += PRINT_ENUM32(particle_type, ParticleTypeNames, n_spaces) + "\n";
    print_str += PRINT_VAR(num_collisions_this_branch, n_spaces) + "\n";
    print_str += PRINT_VAR(zaid, n_spaces) + "\n";
    print_str += PRINT_STR("reaction_type : " + reaction_type_as_string(), n_spaces) + "\n";
    return print_str;
  }
};

MCNPY_CORE_EXPORT struct Termination {
  static const EventType type = EventType::TER;

  double x;
  double y;
  double z;
  double u;
  double v;
  double w;
  double energy;
  double weight;
  double time;
  int64_t nps;
  int32_t node;
  int32_t material_id;
  int32_t cell_id;
  ParticleType particle_type;
  int32_t num_collisions_this_branch;
  int32_t termination_type;

  // Termination Types by particle
  enum class All : int32_t {
    ESCAPE = 1,
    ENERGY_CUTOFF = 2,
    TIME_CUTOFF = 3,
    WEIGHT_WINDOW = 4,
    CELL_IMPORTANCE = 5,
    WEIGHT_CUTOFF = 6,
    ENERGY_IMPORTANCE = 7,
    DXTRAN = 8,
    FORCED_COLLISION = 9,
    EXPONENTIAL_TRANSFORM = 10
  };
  enum class Neutron : int32_t {
    DOWNSCATTERING = 11,
    CAPTURE = 12,
    N_XN = 13,
    FISSION = 14,
    NUCLEAR_INTERACTION = 15,
    PARTICLE_DECAY = 16,
    TABULAR_BOUNDARY = 17
  };
  enum class Photon : int32_t { COMPTON_SCATTER = 11, CAPTURE = 12, PAIR_PRODUCTION = 13, PHOTONUCLEAR = 14 };
  enum class Electron : int32_t { SCATTER = 11, BREMSSTRAHLUNG = 12, INTERACTION_DECAY = 13 };
  enum class Neutral : int32_t { NUCLEAR_INTERACTION = 11, ELASTIC_SCATTER = 12, DECAY = 13 };
  enum class Charged : int32_t {
    MULTIPLE_SCATTER = 11,
    BREMSSTRAHLUNG = 12,
    NUCLEAR_INTERACTION = 13,
    ELASTIC_SCATTER = 14,
    DECAY = 15,
    CAPTURE = 16,
    TABULAR_SAMPLING = 17
  };

  static const std::map<All, std::string> AllNames;
  static const std::map<Neutron, std::string> NeutronNames;
  static const std::map<Photon, std::string> PhotonNames;
  static const std::map<Electron, std::string> ElectronNames;
  static const std::map<Neutral, std::string> NeutralNames;
  static const std::map<Charged, std::string> ChargedNames;

  using TerminationType =
      std::variant<const All, const Neutron, const Photon, const Electron, const Neutral, const Charged>;

  std::string type_as_string() const {
    std::string s;

    auto ter_enum = termination_enum();
    std::visit(
        [&s](const TerminationType &ter_type) {
          if (std::holds_alternative<const All>(ter_type)) {
            s += "ALL:" + getEnumName<All>(std::get<const All>(ter_type), AllNames);
          } else if (std::holds_alternative<const Neutron>(ter_type)) {
            s += "NEUTRON:" + getEnumName<Neutron>(std::get<const Neutron>(ter_type), NeutronNames);
          } else if (std::holds_alternative<const Photon>(ter_type)) {
            s += "PHOTON:" + getEnumName<Photon>(std::get<const Photon>(ter_type), PhotonNames);
          } else if (std::holds_alternative<const Electron>(ter_type)) {
            s += "ELECTRON:" + getEnumName<Electron>(std::get<const Electron>(ter_type), ElectronNames);
          } else if (std::holds_alternative<const Neutral>(ter_type)) {
            s += "NEUTRAL:" + getEnumName<Neutral>(std::get<const Neutral>(ter_type), NeutralNames);
          } else if (std::holds_alternative<const Charged>(ter_type)) {
            s += "CHARGED:" + getEnumName<Charged>(std::get<const Charged>(ter_type), ChargedNames);
          } else {
            s += "UNKNOWN:UNKNOWN";
          }
        },
        ter_enum);

    return s;
  }

  std::string print(unsigned int n_spaces = 0) const {
    std::string print_str;
    print_str += PRINT_STR("Type : Termination", n_spaces) + "\n";
    print_str += PRINT_VAR(x, n_spaces) + "\n";
    print_str += PRINT_VAR(y, n_spaces) + "\n";
    print_str += PRINT_VAR(z, n_spaces) + "\n";
    print_str += PRINT_VAR(u, n_spaces) + "\n";
    print_str += PRINT_VAR(v, n_spaces) + "\n";
    print_str += PRINT_VAR(w, n_spaces) + "\n";
    print_str += PRINT_VAR(energy, n_spaces) + "\n";
    print_str += PRINT_VAR(weight, n_spaces) + "\n";
    print_str += PRINT_VAR(time, n_spaces) + "\n";
    print_str += PRINT_VAR(nps, n_spaces) + "\n";
    print_str += PRINT_VAR(node, n_spaces) + "\n";
    print_str += PRINT_VAR(material_id, n_spaces) + "\n";
    print_str += PRINT_VAR(cell_id, n_spaces) + "\n";
    print_str += PRINT_ENUM32(particle_type, ParticleTypeNames, n_spaces) + "\n";
    print_str += PRINT_VAR(num_collisions_this_branch, n_spaces) + "\n";
    print_str += PRINT_VAR(termination_type, n_spaces) + " (" + type_as_string() + ")\n";
    return print_str;
  }

  TerminationType termination_enum() const {
    if (termination_type <= 10)
      return All(termination_type);

    switch (particle_type) {
    case ParticleType::NEUTRON:
      return Neutron(termination_type);
      break;
    case ParticleType::PHOTON:
      return Photon(termination_type);
      break;
    case ParticleType::ELECTRON:
      return Electron(termination_type);
      break;
    case ParticleType::AXI0:
    case ParticleType::ALAMBDA0:
    case ParticleType::K0_LONG:
    case ParticleType::K0_SHORT:
    case ParticleType::PI_ZERO:
    case ParticleType::ANU_M:
    case ParticleType::ANU_E:
    case ParticleType::SIGMA_ZERO:
    case ParticleType::ASIGMA_ZERO:
    case ParticleType::PIDROGEN:
    case ParticleType::XI0:
    case ParticleType::LAMBDA0:
    case ParticleType::NU_M:
    case ParticleType::NU_E:
    case ParticleType::ANEUTRON:
      return Neutral(termination_type);
      break;
    case ParticleType::HEAVY_ION:
    case ParticleType::K_MINUS:
    case ParticleType::PI_MINUS:
    case ParticleType::ALPHA:
    case ParticleType::HELION:
    case ParticleType::AOMEGA_MINUS:
    case ParticleType::XI_PLUS:
    case ParticleType::ASIGMA_MINUS:
    case ParticleType::ASIGMA_PLUS:
    case ParticleType::K_PLUS:
    case ParticleType::PI_PLUS:
    case ParticleType::APROTON:
    case ParticleType::MU_PLUS:
    case ParticleType::OMEGA_MINUS:
    case ParticleType::XI_MINUS:
    case ParticleType::SIGMA_MINUS:
    case ParticleType::SIGMA_PLUS:
    case ParticleType::PROTON:
    case ParticleType::POSITRON:
    case ParticleType::MU_MINUS:
      return Charged(termination_type);
      break;
    default:
      throw std::out_of_range(std::format(
          "Cannot determine termination type for particle_type = {}", getEnumName(particle_type, ParticleTypeNames)));
      break;
    }
  }
};

inline const std::map<Bank::Neutron, std::string> Bank::NeutronNames = {{Bank::Neutron::INELASTIC_SAB, "INELASTIC_SAB"},
    {Bank::Neutron::ELASTIC_SAB, "ELASTIC_SAB"},
    {Bank::Neutron::ELASTIC_INELASTIC_SCATTER, "ELASTIC_INELASTIC_SCATTER"}, {Bank::Neutron::ENDF_MT, "ENDF_MT"},
    {Bank::Neutron::CORRESPONDING_COLLISION, "CORRESPONDING_COLLISION"}};

inline const std::map<Bank::Photon, std::string> Bank::PhotonNames = {
    {Bank::Photon::INCOHERENT_SCATTER, "INCOHERENT_SCATTER"}, {Bank::Photon::COHERENT_SCATTER, "COHERENT_SCATTER"},
    {Bank::Photon::FLUORESCENCE_SINGLE, "FLUORESCENCE_SINGLE"},
    {Bank::Photon::FLUORESCENCE_DOUBLE, "FLUORESCENCE_DOUBLE"}, {Bank::Photon::PAIR_PRODUCTION, "PAIR_PRODUCTION"},
    {Bank::Photon::CORRESPONDING_COLLISION, "CORRESPONDING_COLLISION"}};

inline const std::map<Collision::Neutron, std::string> Collision::NeutronNames = {
    {Collision::Neutron::INELASTIC_SAB, "INELASTIC_SAB"}, {Collision::Neutron::ELASTIC_SAB, "ELASTIC_SAB"},
    {Collision::Neutron::ENDF_MT, "ENDF_MT"}};

inline const std::map<Collision::Photon, std::string> Collision::PhotonNames = {
    {Collision::Photon::INCOHERENT_SCATTER, "INCOHERENT_SCATTER"},
    {Collision::Photon::COHERENT_SCATTER, "COHERENT_SCATTER"}, {Collision::Photon::FLUORESCENCE, "FLUORESCENCE"},
    {Collision::Photon::PAIR_PRODUCTION, "PAIR_PRODUCTION"}};

inline const std::map<Termination::All, std::string> Termination::AllNames = {{Termination::All::ESCAPE, "ESCAPE"},
    {Termination::All::ENERGY_CUTOFF, "ENERGY_CUTOFF"}, {Termination::All::TIME_CUTOFF, "TIME_CUTOFF"},
    {Termination::All::WEIGHT_WINDOW, "WEIGHT_WINDOW"}, {Termination::All::CELL_IMPORTANCE, "CELL_IMPORTANCE"},
    {Termination::All::WEIGHT_CUTOFF, "WEIGHT_CUTOFF"}, {Termination::All::ENERGY_IMPORTANCE, "ENERGY_IMPORTANCE"},
    {Termination::All::DXTRAN, "DXTRAN"}, {Termination::All::FORCED_COLLISION, "FORCED_COLLISION"},
    {Termination::All::EXPONENTIAL_TRANSFORM, "EXPONENTIAL_TRANSFORM"}};

inline const std::map<Termination::Neutron, std::string> Termination::NeutronNames = {
    {Termination::Neutron::DOWNSCATTERING, "DOWNSCATTERING"},
    {Termination::Neutron::CAPTURE, "CAPTURE"},
    {Termination::Neutron::N_XN, "N_XN"},
    {Termination::Neutron::FISSION, "FISSION"},
    {Termination::Neutron::NUCLEAR_INTERACTION, "NUCLEAR_INTERACTION"},
    {Termination::Neutron::PARTICLE_DECAY, "PARTICLE_DECAY"},
    {Termination::Neutron::TABULAR_BOUNDARY, "TABULAR_BOUNDARY"},
};

inline const std::map<Termination::Photon, std::string> Termination::PhotonNames = {
    {Termination::Photon::COMPTON_SCATTER, "COMPTON_SCATTER"},
    {Termination::Photon::CAPTURE, "CAPTURE"},
    {Termination::Photon::PAIR_PRODUCTION, "PAIR_PRODUCTION"},
    {Termination::Photon::PHOTONUCLEAR, "PHOTONUCLEAR"},
};

inline const std::map<Termination::Electron, std::string> Termination::ElectronNames = {
    {Termination::Electron::SCATTER, "SCATTER"},
    {Termination::Electron::BREMSSTRAHLUNG, "BREMSSTRAHLUNG"},
    {Termination::Electron::INTERACTION_DECAY, "INTERACTION_DECAY"},
};

inline const std::map<Termination::Neutral, std::string> Termination::NeutralNames = {
    {Termination::Neutral::NUCLEAR_INTERACTION, "NUCLEAR_INTERACTION"},
    {Termination::Neutral::ELASTIC_SCATTER, "ELASTIC_SCATTER"},
    {Termination::Neutral::DECAY, "DECAY"},
};

inline const std::map<Termination::Charged, std::string> Termination::ChargedNames = {
    {Termination::Charged::MULTIPLE_SCATTER, "MULTIPLE_SCATTER"},
    {Termination::Charged::BREMSSTRAHLUNG, "BREMSSTRAHLUNG"},
    {Termination::Charged::NUCLEAR_INTERACTION, "NUCLEAR_INTERACTION"},
    {Termination::Charged::ELASTIC_SCATTER, "ELASTIC_SCATTER"},
    {Termination::Charged::DECAY, "DECAY"},
    {Termination::Charged::CAPTURE, "CAPTURE"},
    {Termination::Charged::TABULAR_SAMPLING, "TABULAR_SAMPLING"},
};