#include <format>
#include <stdint.h>
#include <string>
#include <vector>

#include <pybind11/native_enum.h>
#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "EventView.h"
#include "Graph.h"
#include "History.h"
#include "Ptrac.h"
#include "PtracTypes.h"

namespace py = pybind11;

PYBIND11_MODULE(mcnpy_py, m, py::mod_gil_not_used()) {
  PYBIND11_NUMPY_DTYPE(RecordLog, nps, node, type, event_array_index);
  PYBIND11_NUMPY_DTYPE(SurfaceCrossing, x, y, z, u, v, w, energy, weight, time, nps, node, material_id, cell_id,
      particle_type, num_collisions_this_branch, surface_id, surface_normal_cosine);
  PYBIND11_NUMPY_DTYPE(Source, x, y, z, u, v, w, energy, weight, time, nps, node, material_id, cell_id, particle_type,
      num_collisions_this_branch, source_type);
  PYBIND11_NUMPY_DTYPE(Bank, x, y, z, u, v, w, energy, weight, time, nps, node, material_id, cell_id, particle_type,
      num_collisions_this_branch, zaid, reaction_type, bank_type);
  PYBIND11_NUMPY_DTYPE(Collision, x, y, z, u, v, w, energy, weight, time, nps, node, material_id, cell_id,
      particle_type, num_collisions_this_branch, zaid, reaction_type);
  PYBIND11_NUMPY_DTYPE(Termination, x, y, z, u, v, w, energy, weight, time, nps, node, material_id, cell_id,
      particle_type, num_collisions_this_branch, termination_type);

  py::native_enum<EventType>(m, "EventType", "enum.Enum")
      .value("SRC", EventType::SRC)
      .value("BNK", EventType::BNK)
      .value("SUR", EventType::SUR)
      .value("COL", EventType::COL)
      .value("TER", EventType::TER)
      .value("LST", EventType::LST)
      .finalize();

  py::native_enum<ParticleType>(m, "ParticleType", "enum.Enum")
      .value("HEAVY_ION", ParticleType::HEAVY_ION)
      .value("K_MINUS", ParticleType::K_MINUS)
      .value("PI_MINUS", ParticleType::PI_MINUS)
      .value("ALPHA", ParticleType::ALPHA)
      .value("HELION", ParticleType::HELION)
      .value("TRITON", ParticleType::TRITON)
      .value("DEUTERON", ParticleType::DEUTERON)
      .value("AOMEGA_MINUS", ParticleType::AOMEGA_MINUS)
      .value("XI_PLUS", ParticleType::XI_PLUS)
      .value("AXI0", ParticleType::AXI0)
      .value("ASIGMA_MINUS", ParticleType::ASIGMA_MINUS)
      .value("ASIGMA_PLUS", ParticleType::ASIGMA_PLUS)
      .value("ALAMBDA0", ParticleType::ALAMBDA0)
      .value("K0_LONG", ParticleType::K0_LONG)
      .value("K0_SHORT", ParticleType::K0_SHORT)
      .value("K_PLUS", ParticleType::K_PLUS)
      .value("PI_ZERO", ParticleType::PI_ZERO)
      .value("PI_PLUS", ParticleType::PI_PLUS)
      .value("APROTON", ParticleType::APROTON)
      .value("ANU_M", ParticleType::ANU_M)
      .value("ANU_E", ParticleType::ANU_E)
      .value("MU_PLUS", ParticleType::MU_PLUS)
      .value("SIGMA_ZERO", ParticleType::SIGMA_ZERO)
      .value("OMEGA_MINUS", ParticleType::OMEGA_MINUS)
      .value("ASIGMA_ZERO", ParticleType::ASIGMA_ZERO)
      .value("XI_MINUS", ParticleType::XI_MINUS)
      .value("PIDROGEN", ParticleType::PIDROGEN)
      .value("XI0", ParticleType::XI0)
      .value("SIGMA_MINUS", ParticleType::SIGMA_MINUS)
      .value("SIGMA_PLUS", ParticleType::SIGMA_PLUS)
      .value("LAMBDA0", ParticleType::LAMBDA0)
      .value("PROTON", ParticleType::PROTON)
      .value("POSITRON", ParticleType::POSITRON)
      .value("NU_M", ParticleType::NU_M)
      .value("NU_E", ParticleType::NU_E)
      .value("ANEUTRON", ParticleType::ANEUTRON)
      .value("MU_MINUS", ParticleType::MU_MINUS)
      .value("ELECTRON", ParticleType::ELECTRON)
      .value("PHOTON", ParticleType::PHOTON)
      .value("NEUTRON", ParticleType::NEUTRON)
      .finalize();

  py::native_enum<SourceType>(m, "SourceType", "enum.Enum")
      .value("USER_DEFINED_SOURCE", SourceType::USER_DEFINED_SOURCE)
      .value("SSR_SOURCE", SourceType::SSR_SOURCE)
      .value("SDEF_SOURCE", SourceType::SDEF_SOURCE)
      .value("KCODE_SOURCE", SourceType::KCODE_SOURCE)
      .finalize();

  py::native_enum<BankType>(m, "BankType", "enum.Enum")
      .value("BNK_DXT_TRACK", BankType::BNK_DXT_TRACK)
      .value("BNK_ERG_TME_SPLIT", BankType::BNK_ERG_TME_SPLIT)
      .value("BNK_WWS_SPLIT", BankType::BNK_WWS_SPLIT)
      .value("BNK_WWC_SPLIT", BankType::BNK_WWC_SPLIT)
      .value("BNK_UNC_TRACK", BankType::BNK_UNC_TRACK)
      .value("BNK_IMP_SPLIT", BankType::BNK_IMP_SPLIT)
      .value("BNK_N_XN_F", BankType::BNK_N_XN_F)
      .value("BNK_N_XG", BankType::BNK_N_XG)
      .value("BNK_FLUORESCENCE", BankType::BNK_FLUORESCENCE)
      .value("BNK_ANNIHILATION", BankType::BNK_ANNIHILATION)
      .value("BNK_PHOTO_ELECTRON", BankType::BNK_PHOTO_ELECTRON)
      .value("BNK_COMPT_ELECTRON", BankType::BNK_COMPT_ELECTRON)
      .value("BNK_PAIR_ELECTRON", BankType::BNK_PAIR_ELECTRON)
      .value("BNK_AUGER_ELECTRON", BankType::BNK_AUGER_ELECTRON)
      .value("BNK_PAIR_POSITRON", BankType::BNK_PAIR_POSITRON)
      .value("BNK_BREMSSTRAHLUNG", BankType::BNK_BREMSSTRAHLUNG)
      .value("BNK_KNOCK_ON", BankType::BNK_KNOCK_ON)
      .value("BNK_K_X_RAY", BankType::BNK_K_X_RAY)
      .value("BNK_N_XG_MG", BankType::BNK_N_XG_MG)
      .value("BNK_N_XF_MG", BankType::BNK_N_XF_MG)
      .value("BNK_N_XN_MG", BankType::BNK_N_XN_MG)
      .value("BNK_G_XG_MG", BankType::BNK_G_XG_MG)
      .value("BNK_ADJ_SPLIT", BankType::BNK_ADJ_SPLIT)
      .value("BNK_WWT_SPLIT", BankType::BNK_WWT_SPLIT)
      .value("BNK_PHOTONUCLEAR", BankType::BNK_PHOTONUCLEAR)
      .value("BNK_DECAY", BankType::BNK_DECAY)
      .value("BNK_NUCLEAR_INT", BankType::BNK_NUCLEAR_INT)
      .value("BNK_RECOIL", BankType::BNK_RECOIL)
      .value("BNK_DXTRAN_ANNIHIL", BankType::BNK_DXTRAN_ANNIHIL)
      .value("BNK_N_CHARGED_PART", BankType::BNK_N_CHARGED_PART)
      .value("BNK_H_CHARGED_PART", BankType::BNK_H_CHARGED_PART)
      .value("BNK_N_TO_TABULAR", BankType::BNK_N_TO_TABULAR)
      .value("BNK_MODEL_UPDAT1", BankType::BNK_MODEL_UPDAT1)
      .value("BNK_MODEL_UPDATE", BankType::BNK_MODEL_UPDATE)
      .value("BNK_DELAYED_NEUTRON", BankType::BNK_DELAYED_NEUTRON)
      .value("BNK_DELAYED_PHOTON", BankType::BNK_DELAYED_PHOTON)
      .value("BNK_DELAYED_BETA", BankType::BNK_DELAYED_BETA)
      .value("BNK_DELAYED_ALPHA", BankType::BNK_DELAYED_ALPHA)
      .value("BNK_DELAYED_POSITRN", BankType::BNK_DELAYED_POSITRN)
      .value("BNK_SPON_FISS", BankType::BNK_SPON_FISS)
      .value("BNK_SURF_SRC", BankType::BNK_SURF_SRC)
      .finalize();

  py::class_<RecordLog>(m, "RecordLog")
      .def_readonly("nps", &RecordLog::nps)
      .def_readonly("node", &RecordLog::node)
      .def_readonly("type", &RecordLog::type)
      .def_readonly("event_array_index", &RecordLog::event_array_index)
      .def("__repr__", [](const RecordLog &r) {
        std::string s;
        s += std::format("<RecordLog nps={} {} index={}>", r.nps, EventTypeNames.at(r.type), r.event_array_index);
        return s;
      });

  py::class_<Source>(m, "Source")
      .def_readonly("x", &Source::x)
      .def_readonly("y", &Source::y)
      .def_readonly("z", &Source::z)
      .def_readonly("u", &Source::u)
      .def_readonly("v", &Source::v)
      .def_readonly("w", &Source::w)
      .def_readonly("energy", &Source::energy)
      .def_readonly("weight", &Source::weight)
      .def_readonly("time", &Source::time)
      .def_readonly("nps", &Source::nps)
      .def_readonly("node", &Source::node)
      .def_readonly("material_id", &Source::material_id)
      .def_readonly("cell_id", &Source::cell_id)
      .def_readonly("particle_type", &Source::particle_type)
      .def_readonly("num_collisions_this_branch", &Source::num_collisions_this_branch)
      .def_readonly("source_type", &Source::source_type)
      .def_readonly_static("type", &Source::type)
      .def("__repr__",
          [](const Source &e) {
            std::string s;
            s += std::format(
                "<Source {} type={}>", ParticleTypeNames.at(e.particle_type), SourceTypeNames.at(e.source_type));
            return s;
          })
      .def(
          "print", [](const Source &e, size_t n_spaces) { py::print(e.print(n_spaces)); }, py::arg("n_spaces") = 0)
      .def("text", [](const Source &e, size_t n_spaces) { return e.print(n_spaces); }, py::arg("n_spaces") = 0);

  py::class_<SurfaceCrossing>(m, "SurfaceCrossing")
      .def_readonly("x", &SurfaceCrossing::x)
      .def_readonly("y", &SurfaceCrossing::y)
      .def_readonly("z", &SurfaceCrossing::z)
      .def_readonly("u", &SurfaceCrossing::u)
      .def_readonly("v", &SurfaceCrossing::v)
      .def_readonly("w", &SurfaceCrossing::w)
      .def_readonly("energy", &SurfaceCrossing::energy)
      .def_readonly("weight", &SurfaceCrossing::weight)
      .def_readonly("time", &SurfaceCrossing::time)
      .def_readonly("nps", &SurfaceCrossing::nps)
      .def_readonly("node", &SurfaceCrossing::node)
      .def_readonly("material_id", &SurfaceCrossing::material_id)
      .def_readonly("cell_id", &SurfaceCrossing::cell_id)
      .def_readonly("particle_type", &SurfaceCrossing::particle_type)
      .def_readonly("num_collisions_this_branch", &SurfaceCrossing::num_collisions_this_branch)
      .def_readonly("surface_id", &SurfaceCrossing::surface_id)
      .def_readonly("surface_normal_cosine", &SurfaceCrossing::surface_normal_cosine)
      .def_readonly_static("type", &SurfaceCrossing::type)
      .def("__repr__",
          [](const SurfaceCrossing &e) {
            std::string s;
            s += std::format("<SurfaceCrossing {} surface_id={}>", ParticleTypeNames.at(e.particle_type), e.surface_id);
            return s;
          })
      .def(
          "print", [](const SurfaceCrossing &e, size_t n_spaces) { py::print(e.print(n_spaces)); },
          py::arg("n_spaces") = 0)
      .def(
          "text", [](const SurfaceCrossing &e, size_t n_spaces) { return e.print(n_spaces); }, py::arg("n_spaces") = 0);

  py::class_<Bank> bank(m, "Bank");

  py::native_enum<Bank::Neutron>(bank, "Neutron", "enum.Enum")
      .value("INELASTIC_SAB", Bank::Neutron::INELASTIC_SAB)
      .value("ELASTIC_SAB", Bank::Neutron::ELASTIC_SAB)
      .value("ELASTIC_INELASTIC_SCATTER", Bank::Neutron::ELASTIC_INELASTIC_SCATTER)
      .value("ENDF_MT", Bank::Neutron::ENDF_MT)
      .value("CORRESPONDING_COLLISION", Bank::Neutron::CORRESPONDING_COLLISION)
      .finalize();

  py::native_enum<Bank::Photon>(bank, "Photon", "enum.Enum")
      .value("INCOHERENT_SCATTER", Bank::Photon::INCOHERENT_SCATTER)
      .value("COHERENT_SCATTER", Bank::Photon::COHERENT_SCATTER)
      .value("FLUORESCENCE_SINGLE", Bank::Photon::FLUORESCENCE_SINGLE)
      .value("FLUORESCENCE_DOUBLE", Bank::Photon::FLUORESCENCE_DOUBLE)
      .value("PAIR_PRODUCTION", Bank::Photon::PAIR_PRODUCTION)
      .value("CORRESPONDING_COLLISION", Bank::Photon::CORRESPONDING_COLLISION)
      .finalize();

  bank.def_readonly("x", &Bank::x)
      .def_readonly("y", &Bank::y)
      .def_readonly("z", &Bank::z)
      .def_readonly("u", &Bank::u)
      .def_readonly("v", &Bank::v)
      .def_readonly("w", &Bank::w)
      .def_readonly("energy", &Bank::energy)
      .def_readonly("weight", &Bank::weight)
      .def_readonly("time", &Bank::time)
      .def_readonly("nps", &Bank::nps)
      .def_readonly("node", &Bank::node)
      .def_readonly("material_id", &Bank::material_id)
      .def_readonly("cell_id", &Bank::cell_id)
      .def_readonly("particle_type", &Bank::particle_type)
      .def_readonly("num_collisions_this_branch", &Bank::num_collisions_this_branch)
      .def_readonly("zaid", &Bank::zaid)
      .def_readonly("reaction_type", &Bank::reaction_type)
      .def_readonly("bank_type", &Bank::bank_type)
      .def("reaction_type_string", &Bank::reaction_type_as_string)
      .def("reaction_type_enum", &Bank::reaction_type_enum)
      .def_readonly_static("type", &Bank::type)
      .def("__repr__",
          [](const Bank &e) {
            std::string s;
            s += std::format("<Bank {} type={} reaction_type={}>", ParticleTypeNames.at(e.particle_type),
                BankTypeNames.at(e.bank_type), e.reaction_type_as_string());
            return s;
          })
      .def(
          "print", [](const Bank &e, size_t n_spaces) { py::print(e.print(n_spaces)); }, py::arg("n_spaces") = 0)
      .def("text", [](const Bank &e, size_t n_spaces) { return e.print(n_spaces); }, py::arg("n_spaces") = 0);



  py::class_<Collision> collision(m, "Collision");

  py::native_enum<Collision::Neutron>(collision, "Neutron", "enum.Enum")
      .value("INELASTIC_SAB", Collision::Neutron::INELASTIC_SAB)
      .value("ELASTIC_SAB", Collision::Neutron::ELASTIC_SAB)
      .value("ENDF_MT", Collision::Neutron::ENDF_MT)
      .finalize();

  py::native_enum<Collision::Photon>(collision, "Photon", "enum.Enum")
      .value("INCOHERENT_SCATTER", Collision::Photon::INCOHERENT_SCATTER)
      .value("COHERENT_SCATTER", Collision::Photon::COHERENT_SCATTER)
      .value("FLUORESCENCE", Collision::Photon::FLUORESCENCE)
      .value("PAIR_PRODUCTION", Collision::Photon::PAIR_PRODUCTION)
      .finalize();

  collision.def_readonly("x", &Collision::x)
      .def_readonly("y", &Collision::y)
      .def_readonly("z", &Collision::z)
      .def_readonly("u", &Collision::u)
      .def_readonly("v", &Collision::v)
      .def_readonly("w", &Collision::w)
      .def_readonly("energy", &Collision::energy)
      .def_readonly("weight", &Collision::weight)
      .def_readonly("time", &Collision::time)
      .def_readonly("nps", &Collision::nps)
      .def_readonly("node", &Collision::node)
      .def_readonly("material_id", &Collision::material_id)
      .def_readonly("cell_id", &Collision::cell_id)
      .def_readonly("particle_type", &Collision::particle_type)
      .def_readonly("num_collisions_this_branch", &Collision::num_collisions_this_branch)
      .def_readonly("zaid", &Collision::zaid)
      .def_readonly("reaction_type", &Collision::reaction_type)
      .def("reaction_type_string", &Collision::reaction_type_as_string)
      .def("reaction_type_enum", &Collision::reaction_type_enum)
      .def_readonly_static("type", &Collision::type)
      .def("__repr__",
          [](const Collision &e) {
            std::string s;
            s += std::format(
                "<Collision {} reaction_type={}>", ParticleTypeNames.at(e.particle_type), e.reaction_type_as_string());
            return s;
          })
      .def(
          "print", [](const Collision &e, size_t n_spaces) { py::print(e.print(n_spaces)); }, py::arg("n_spaces") = 0)
      .def("text", [](const Collision &e, size_t n_spaces) { return e.print(n_spaces); }, py::arg("n_spaces") = 0);

  py::class_<Termination> termination(m, "Termination");

  py::native_enum<Termination::All>(termination, "All", "enum.Enum")
      .value("ESCAPE", Termination::All::ESCAPE)
      .value("ENERGY_CUTOFF", Termination::All::ENERGY_CUTOFF)
      .value("TIME_CUTOFF", Termination::All::TIME_CUTOFF)
      .value("WEIGHT_WINDOW", Termination::All::WEIGHT_WINDOW)
      .value("CELL_IMPORTANCE", Termination::All::CELL_IMPORTANCE)
      .value("WEIGHT_CUTOFF", Termination::All::WEIGHT_CUTOFF)
      .value("ENERGY_IMPORTANCE", Termination::All::ENERGY_IMPORTANCE)
      .value("DXTRAN", Termination::All::DXTRAN)
      .value("FORCED_COLLISION", Termination::All::FORCED_COLLISION)
      .value("EXPONENTIAL_TRANSFORM", Termination::All::EXPONENTIAL_TRANSFORM)
      .finalize();

  py::native_enum<Termination::Neutron>(termination, "Neutron", "enum.Enum")
      .value("DOWNSCATTERING", Termination::Neutron::DOWNSCATTERING)
      .value("CAPTURE", Termination::Neutron::CAPTURE)
      .value("N_XN", Termination::Neutron::N_XN)
      .value("FISSION", Termination::Neutron::FISSION)
      .value("NUCLEAR_INTERACTION", Termination::Neutron::NUCLEAR_INTERACTION)
      .value("PARTICLE_DECAY", Termination::Neutron::PARTICLE_DECAY)
      .value("TABULAR_BOUNDARY", Termination::Neutron::TABULAR_BOUNDARY)
      .finalize();

  py::native_enum<Termination::Photon>(termination, "Photon", "enum.Enum")
      .value("COMPTON_SCATTER", Termination::Photon::COMPTON_SCATTER)
      .value("CAPTURE", Termination::Photon::CAPTURE)
      .value("PAIR_PRODUCTION", Termination::Photon::PAIR_PRODUCTION)
      .value("PHOTONUCLEAR", Termination::Photon::PHOTONUCLEAR)
      .finalize();

  py::native_enum<Termination::Electron>(termination, "Electron", "enum.Enum")
      .value("SCATTER", Termination::Electron::SCATTER)
      .value("BREMSSTRAHLUNG", Termination::Electron::BREMSSTRAHLUNG)
      .value("INTERACTION_DECAY", Termination::Electron::INTERACTION_DECAY)
      .finalize();

  py::native_enum<Termination::Neutral>(termination, "Neutral", "enum.Enum")
      .value("NUCLEAR_INTERACTION", Termination::Neutral::NUCLEAR_INTERACTION)
      .value("ELASTIC_SCATTER", Termination::Neutral::ELASTIC_SCATTER)
      .value("DECAY", Termination::Neutral::DECAY)
      .finalize();

  py::native_enum<Termination::Charged>(termination, "Charged", "enum.Enum")
      .value("MULTIPLE_SCATTER", Termination::Charged::MULTIPLE_SCATTER)
      .value("BREMSSTRAHLUNG", Termination::Charged::BREMSSTRAHLUNG)
      .value("NUCLEAR_INTERACTION", Termination::Charged::NUCLEAR_INTERACTION)
      .value("ELASTIC_SCATTER", Termination::Charged::ELASTIC_SCATTER)
      .value("DECAY", Termination::Charged::DECAY)
      .value("CAPTURE", Termination::Charged::CAPTURE)
      .value("TABULAR_SAMPLING", Termination::Charged::TABULAR_SAMPLING)
      .finalize();

  termination.def_readonly("x", &Termination::x)
      .def_readonly("y", &Termination::y)
      .def_readonly("z", &Termination::z)
      .def_readonly("u", &Termination::u)
      .def_readonly("v", &Termination::v)
      .def_readonly("w", &Termination::w)
      .def_readonly("energy", &Termination::energy)
      .def_readonly("weight", &Termination::weight)
      .def_readonly("time", &Termination::time)
      .def_readonly("nps", &Termination::nps)
      .def_readonly("node", &Termination::node)
      .def_readonly("material_id", &Termination::material_id)
      .def_readonly("cell_id", &Termination::cell_id)
      .def_readonly("particle_type", &Termination::particle_type)
      .def_readonly("num_collisions_this_branch", &Termination::num_collisions_this_branch)
      .def_readonly("termination_type", &Termination::termination_type)
      .def_readonly_static("type", &Termination::type)
      .def("termination_enum", &Termination::termination_enum)
      .def("__repr__",
          [](const Termination &e) {
            std::string s;
            s += std::format("<Termination {} type={}>", ParticleTypeNames.at(e.particle_type), e.type_as_string());
            return s;
          })
      .def(
          "print", [](const Termination &e, size_t n_spaces) { py::print(e.print(n_spaces)); }, py::arg("n_spaces") = 0)
      .def("text", [](const Termination &e, size_t n_spaces) { return e.print(n_spaces); }, py::arg("n_spaces") = 0);

  py::class_<Ptrac>(m, "Ptrac")
      .def(py::init([](const std::string &arg) {
        Ptrac p(arg);
        p.load_data();
        return p;
      }))
      .def_property_readonly("filename", &Ptrac::filename)
      .def_property_readonly("record_log",
          [](Ptrac &p) {
            auto r = p.getRecordLog();
            return py::array(py::buffer_info(r.data(), r.size(), true));
          })
      .def_property_readonly("surface_crossing",
          [](Ptrac &p) {
            auto r = p.getSurfaceCrossing();
            return py::array(py::buffer_info(r.data(), r.size(), true));
          })
      .def_property_readonly("source",
          [](Ptrac &p) {
            auto r = p.getSource();
            return py::array(py::buffer_info(r.data(), r.size(), true));
          })
      .def_property_readonly("bank",
          [](Ptrac &p) {
            auto r = p.getBank();
            return py::array(py::buffer_info(r.data(), r.size(), true));
          })
      .def_property_readonly("collision",
          [](Ptrac &p) {
            auto r = p.getCollision();
            return py::array(py::buffer_info(r.data(), r.size(), true));
          })
      .def_property_readonly("termination",
          [](Ptrac &p) {
            auto r = p.getTermination();
            return py::array(py::buffer_info(r.data(), r.size(), true));
          })
      .def_property_readonly("history_indices",
          [](Ptrac &p) {
            auto r = p.getHistoryIndices();
            return py::array(py::buffer_info(r.data(), r.size(), true));
          })
      .def_property_readonly("max_histories", &Ptrac::max_histories)
      .def("get_history", &Ptrac::get_history)
      .def("get_event",
          [](Ptrac &self, int index) -> py::object {
            int event_index = index;

            if (event_index < 0)
              event_index += self.max_histories();

            if (event_index < 0)
              throw std::out_of_range(std::format("index {} out of range.", index));

            auto ev = self.get_event(event_index);
            if (ev.is_Source())
              return py::cast(ev.as_Source(), py::return_value_policy::reference);
            else if (ev.is_Bank())
              return py::cast(ev.as_Bank(), py::return_value_policy::reference);
            else if (ev.is_SurfaceCrossing())
              return py::cast(ev.as_SurfaceCrossing(), py::return_value_policy::reference);
            else if (ev.is_Collision())
              return py::cast(ev.as_Collision(), py::return_value_policy::reference);
            else if (ev.is_Termination())
              return py::cast(ev.as_Termination(), py::return_value_policy::reference);
            else
              return py::none();
          })
      .def("__repr__",
          [](const Ptrac &p) {
            std::string s;
            s += std::format("<Ptrac filename={} n_histories={}>", p.filename(), p.getHistoryIndices().size() - 1);
            return s;
          })
      .def(
          "__iter__", [](const Ptrac &p) { return py::make_iterator(p.begin(), p.end()); }, py::keep_alive<0, 1>())
      .def("__len__", &Ptrac::max_histories)
      .def("__getitem__", [](const Ptrac &self, int index) -> const History { return self.get_history(index); });

  py::class_<History, std::shared_ptr<History>>(m, "History")
      .def_property_readonly("nps", [](History &h) { return h.nps(); })
      .def_property_readonly("n_events", [](History &h) { return h.n_events(); })
      .def("get_event",
          [](History &self, int index) -> py::object {
            int event_index = index;

            if (event_index < 0)
              event_index += self.n_events();

            if (event_index < 0)
              throw std::out_of_range(std::format("index {} out of range.", index));

            auto ev = self.get_event(event_index);
            if (ev.is_Source())
              return py::cast(ev.as_Source(), py::return_value_policy::reference);
            else if (ev.is_Bank())
              return py::cast(ev.as_Bank(), py::return_value_policy::reference);
            else if (ev.is_SurfaceCrossing())
              return py::cast(ev.as_SurfaceCrossing(), py::return_value_policy::reference);
            else if (ev.is_Collision())
              return py::cast(ev.as_Collision(), py::return_value_policy::reference);
            else if (ev.is_Termination())
              return py::cast(ev.as_Termination(), py::return_value_policy::reference);
            else
              return py::none();
          })
      .def("get_events",
          [](History &self) -> py::object {
            py::list python_list;

            for (size_t i = 0; i < self.n_events(); i++) {
              auto ev = self.get_event(i);
              if (ev.is_Source())
                python_list.append(py::cast(ev.as_Source(), py::return_value_policy::reference));
              else if (ev.is_Bank())
                python_list.append(py::cast(ev.as_Bank(), py::return_value_policy::reference));
              else if (ev.is_SurfaceCrossing())
                python_list.append(py::cast(ev.as_SurfaceCrossing(), py::return_value_policy::reference));
              else if (ev.is_Collision())
                python_list.append(py::cast(ev.as_Collision(), py::return_value_policy::reference));
              else if (ev.is_Termination())
                python_list.append(py::cast(ev.as_Termination(), py::return_value_policy::reference));
              else
                python_list.append(py::none());
            }

            return python_list;
          })
      .def("print", [](const History &h) { py::print(h.print()); })
      .def("as_graph",
          [](History &h) {
            auto g = h.as_graph();
            g->parse_events();
            return g;
          })
      .def("__repr__",
          [](const History &h) {
            std::string s;
            s += std::format("<History nps={} n_events={}>", h.nps(), h.n_events());
            return s;
          })
      .def("__len__", &History::n_events)
      .def("__getitem__", [](History &self, int index) -> py::object {
        int event_index = index;

        if (event_index < 0)
          event_index += self.n_events();

        if (event_index < 0)
          throw std::out_of_range(std::format("index {} out of range.", index));

        auto ev = self.get_event(event_index);
        if (ev.is_Source())
          return py::cast(ev.as_Source(), py::return_value_policy::reference);
        else if (ev.is_Bank())
          return py::cast(ev.as_Bank(), py::return_value_policy::reference);
        else if (ev.is_SurfaceCrossing())
          return py::cast(ev.as_SurfaceCrossing(), py::return_value_policy::reference);
        else if (ev.is_Collision())
          return py::cast(ev.as_Collision(), py::return_value_policy::reference);
        else if (ev.is_Termination())
          return py::cast(ev.as_Termination(), py::return_value_policy::reference);
        else
          return py::none();
      });

  py::class_<Graph, History, std::shared_ptr<Graph>>(m, "Graph")
      .def("print", [](const Graph &g) { py::print(g.print()); })
      .def("get_index_parent", &Graph::get_index_parent)
      .def("get_index_children", &Graph::get_index_children)
      .def("reset", &Graph::reset)
      .def("parse_events", &Graph::parse_events)
      .def("get_parents", &Graph::get_parents)
      .def("__repr__",
          [](const Graph &g) {
            std::string s;
            s += std::format("<Graph nps={} n_events={}>", g.nps(), g.n_events());
            return s;
          })
      .def("__len__", &Graph::n_events)
      .def("__getitem__", [](const Graph &self, int index) -> py::object {
        py::tuple python_list;
        auto item = self.get(index);
        auto ev = std::get<0>(item);
        auto parents = std::get<1>(item);
        auto children = std::get<2>(item);

        if (ev.is_Source()) {
          auto ev_obj = py::cast(ev.as_Source(), py::return_value_policy::reference);
          return py::make_tuple(ev_obj, parents, children);
        } else if (ev.is_Bank()) {
          auto ev_obj = py::cast(ev.as_Bank(), py::return_value_policy::reference);
          return py::make_tuple(ev_obj, parents, children);
        } else if (ev.is_SurfaceCrossing()) {
          auto ev_obj = py::cast(ev.as_SurfaceCrossing(), py::return_value_policy::reference);
          return py::make_tuple(ev_obj, parents, children);
        } else if (ev.is_Collision()) {
          auto ev_obj = py::cast(ev.as_Collision(), py::return_value_policy::reference);
          return py::make_tuple(ev_obj, parents, children);
        } else if (ev.is_Termination()) {
          auto ev_obj = py::cast(ev.as_Termination(), py::return_value_policy::reference);
          return py::make_tuple(ev_obj, parents, children);
        } else {
          auto ev_obj = py::none();
          return py::make_tuple(ev_obj, parents, children);
        }
      });
}
