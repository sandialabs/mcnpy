import igraph as ig
import numpy as np
import matplotlib.pyplot as plt
import matplotlib.colors as mcolors
from matplotlib.lines import Line2D
from matplotlib.patches import Patch
import matplotlib.gridspec as gridspec
from matplotlib.widgets import TextBox, Button
from functools import partial

import mcnpy

colors = mcolors.TABLEAU_COLORS


def create_igraph(mcnp_g):
    g = ig.Graph(n=len(mcnp_g), vertex_attrs={'event': mcnp_g.get_events()}, directed=True)

    parents = mcnp_g.get_parents()

    edges = [(parent, child) for child, parent in enumerate(parents) if parent != -1]
    g.add_edges(edges)

    return g


def particle_to_shape(event):
    match event.particle_type:
        case mcnpy.ParticleType.NEUTRON:
            return "circle"
        case mcnpy.ParticleType.PHOTON:
            return "triangle"
        case _:
            return "square"


def event_to_color(event):

    colors = mcolors.TABLEAU_COLORS

    if event.type == mcnpy.EventType.SRC:
        return colors["tab:blue"]

    if event.type == mcnpy.EventType.BNK:
        return colors["tab:gray"]

    if event.type == mcnpy.EventType.SUR:
        return colors["tab:pink"]

    # neutron
    particle = event.particle_type

    if particle == mcnpy.ParticleType.NEUTRON:
        if event.type == mcnpy.EventType.COL:
            rxn = event.reaction_type
            if rxn >= 18 and rxn <= 21:
                return colors["tab:orange"]
            if rxn == 16 or rxn == 17 or rxn == 37:
                return colors["tab:green"]
            if rxn >= 51 and rxn <= 91:
                return colors["tab:purple"]
            if rxn == 2:
                return colors["tab:cyan"]
            if rxn == 101:
                return colors["tab:brown"]
        if event.type == mcnpy.EventType.TER:
            ter_type = event.termination_enum()
            if ter_type == mcnpy.Termination.All.ESCAPE:
                return colors["tab:olive"]
            if ter_type == mcnpy.Termination.Neutron.FISSION:
                return colors["tab:orange"]
            if ter_type == mcnpy.Termination.Neutron.N_XN:
                return colors["tab:green"]
            if ter_type == mcnpy.Termination.Neutron.CAPTURE:
                return colors["tab:brown"]

    if particle == mcnpy.ParticleType.PHOTON:
        if event.type == mcnpy.EventType.COL:
            rxn = event.reaction_type
            if rxn == -2:
                return colors["tab:green"]
            if rxn == -1:
                return colors["tab:purple"]
            if rxn == -4:
                return colors["tab:cyan"]
        if event.type == mcnpy.EventType.TER:
            ter_type = event.termination_enum()
            if ter_type == mcnpy.Termination.All.ESCAPE:
                return colors["tab:olive"]
            if ter_type == mcnpy.Termination.Photon.CAPTURE:
                return colors["tab:orange"]
            if ter_type == mcnpy.Termination.Photon.PAIR_PRODUCTION:
                return colors["tab:brown"]

    return colors["tab:red"]


def picktest(artist, mouseevent):
    edges = artist._edges
    vertices = artist._vertices

    return vertices.contains(mouseevent)


def onpick(fig, g, artist, text, *args, **kwargs):
    mouseevent, _ = args

    if mouseevent.name == "button_press_event":
        v_ind = kwargs["ind"]
        v = g.vs[v_ind][0]
        event_text = v["event"].text()

        lw = artist._vertices.get_linewidths()
        lw[:] = 0.0
        lw[v_ind] = 2.0
        artist._vertices.set_linewidths(lw)

        text.set_text(event_text)

        fig.canvas.draw()


class PtracGUI:

    neutron_rxn_colors = {
        "SOURCE": colors["tab:blue"],
        "BANK": colors["tab:gray"],
        "SURFACE": colors["tab:pink"],
        "FISSION": colors["tab:orange"],
        "N,XN": colors["tab:green"],
        "CAPTURE / DISAP": colors["tab:brown"],
        "INELASTIC": colors["tab:purple"],
        "ELASTIC": colors["tab:cyan"],
        "ESCAPE": colors["tab:olive"],
        "UNKNOWN": colors["tab:red"],
    }

    gamma_rxn_colors = {
        "SOURCE": colors["tab:blue"],
        "BANK": colors["tab:gray"],
        "SURFACE": colors["tab:pink"],
        "Coherent Scatter": colors["tab:green"],
        "Incoherent Scatter": colors["tab:purple"],
        "Capture": colors["tab:orange"],
        "Escape": colors["tab:olive"],
        "Pair Production": colors["tab:cyan"],
        "Pair Production (Loss)": colors["tab:brown"],
        "UNKNOWN": colors["tab:red"],
    }

    def __init__(self, ptrac_filename, init_history=0, skip_sur=False):
        self.ptrac = mcnpy.Ptrac(ptrac_filename)

        self.current_history_index = init_history
        self.skip_sur = skip_sur

        self.fig, [self.graph_ax, self.info_ax] = plt.subplots(
            figsize=(12, 8), ncols=2, width_ratios=[0.7, 0.35]
        )

        plt.subplots_adjust(left=0, right=1, top=1, bottom=0.2, wspace=0)

        axprev = self.fig.add_axes([0.7, 0.05, 0.1, 0.075])
        bprev = Button(axprev, "Previous")
        bprev.on_clicked(self.button_prev)

        axnext = self.fig.add_axes([0.81, 0.05, 0.1, 0.075])
        bnext = Button(axnext, "Next")
        bnext.on_clicked(self.button_next)

        self.history_text_ax = self.fig.add_axes([0.1, 0.05, 0.3, 0.075])
        self.history_text = TextBox(
            self.history_text_ax, "NPS # : ", textalignment="left"
        )
        self.history_text.set_val(f"{self.current_history_index + 1}")
        self.history_text.on_submit(self.load_nps_textbox)

        self.graph_ax.invert_yaxis()

        self.neutron_legend_items = [
            Line2D(
                [0],
                [0],
                marker="o",
                color="w",
                label=rxn,
                markerfacecolor=color,
                markersize=15,
            )
            for rxn, color in self.neutron_rxn_colors.items()
        ]
        self.gamma_legend_items = [
            Line2D(
                [0],
                [0],
                marker="^",
                color="w",
                label=rxn,
                markerfacecolor=color,
                markersize=15,
            )
            for rxn, color in self.gamma_rxn_colors.items()
        ]

        self.info_ax.set_facecolor("#EEEFFF")
        self.info_ax.set_xlim(0, 1)
        self.info_ax.set_ylim(0, 1)
        self.info_ax.axis("off")

        legend1 = self.info_ax.legend(
            handles=self.neutron_legend_items, loc="upper left", title="Neutrons"
        )
        self.info_ax.add_artist(legend1)
        self.info_ax.legend(
            handles=self.gamma_legend_items, loc="upper right", title="Gammas"
        )

        self.text_display = self.info_ax.text(
            0.00,
            0.3,
            "",
            fontsize=11,
            va="center",
            ha="left",
            wrap=True,
            fontfamily="monospace",
        )

        self.history = self.ptrac[self.current_history_index]
        self.graph = create_igraph(
            self.history.as_graph()
        )
        self.display_graph()

    def button_next(self, event):
        new_history = self.current_history_index + 1

        if 0 <= new_history < len(self.ptrac):
            self.current_history_index = new_history

        self.draw_history()

    def button_prev(self, event):
        new_history = self.current_history_index - 1

        if 0 <= new_history < len(self.ptrac):
            self.current_history_index = new_history

        self.draw_history()

    def draw_history(self, history_i=None):
        if history_i is None:
            history_i = self.current_history_index

        if 0 <= history_i < len(self.ptrac):
            self.history = self.ptrac[history_i]
            self.graph = create_igraph(
                self.history.as_graph()
            )
            self.graph_ax.clear()
            self.graph_ax.invert_yaxis()
            self.display_graph()
            self.text_display.set_text("")
            self.history_text.set_val(f"{history_i + 1}")

    def load_nps_textbox(self, expression):
        nps = int(expression)
        if nps != self.current_history_index:
            self.current_history_index = nps - 1

            self.draw_history()

    def display_graph(self):
        layout = self.graph.layout(layout="rt")

        visual_style = {}
        # visual_style["vertex_label"] = [vertex_to_label(v) for v in g.vs]
        visual_style["vertex_shape"] = [
            particle_to_shape(e["event"]) for e in self.graph.vs
        ]
        visual_style["vertex_color"] = [
            event_to_color(e["event"]) for e in self.graph.vs
        ]
        visual_style["vertex_size"] = 30
        visual_style["vertex_label_size"] = 15
        visual_style["vertex_frame_width"] = 0.0
        visual_style["edge_arrow_width"] = 15
        visual_style["edge_width"] = 1

        ig.plot(
            self.graph,
            layout=layout,
            target=self.graph_ax,
            **visual_style,
            markeredgewidth=0.0,
        )

        artist = self.graph_ax.get_children()[0]
        artist.set_picker(picktest)
        artist.figure.canvas.pick_event = partial(
            onpick, self.fig, self.graph, artist, self.text_display
        )

        plt.show()


def run_gui():
    import argparse

    parser = argparse.ArgumentParser()
    parser.add_argument(
        "filename",
        help="The filename of an MCNP PTRAC file to be displayed (in HDF5 format)",
        type=str,
    )
    parser.add_argument(
        "--nps", type=int, default=1, help="Display this NPS history on start"
    )
    parser.add_argument(
        "-s",
        "--skip_surface",
        action="store_true",
        help="Display surface events (default = True)",
    )
    args = parser.parse_args()

    filename = args.filename
    nps = args.nps
    skip_sur = args.skip_surface

    nps = max(1, nps)  # negative numbers default to 1

    PtracGUI(filename, nps - 1, skip_sur)


if __name__ == "__main__":
    run_gui()
