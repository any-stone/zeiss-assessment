"""Behave environment setup for EPB BDD tests.

Uses mock objects to simulate the EPB hardware so tests can run
without a physical serial connection.
"""
import sys
from unittest.mock import MagicMock, patch

# Patch serial before importing EmbeddedPeripheralBoard
sys.modules["serial"] = MagicMock()
sys.modules["serial.tools"] = MagicMock()
sys.modules["serial.tools.list_ports"] = MagicMock()


def before_scenario(context, scenario):
    """Set up a fresh mock EPB instance before each scenario."""
    from unittest.mock import PropertyMock

    context.mock_ctrl_port = MagicMock()
    context.mock_data_port = MagicMock()

    # Internal state tracking for the mock
    context._state = {
        "peripheral_power": False,
        "sound_on": False,
        "scan_mode": None,
        "scanning": False,
        "trigger_source": None,
        "gain": 0.0,
        "gain_int": 0,
        "frequency": 0.0,
        "scan_state": "idle",
    }

    epb = MagicMock()
    context.epb = epb

    # --- Peripheral power ---
    def enable_peripheral_power():
        context._state["peripheral_power"] = True

    def disable_peripheral_power():
        context._state["peripheral_power"] = False

    def is_peripheral_power_on():
        return context._state["peripheral_power"]

    epb.enable_peripheral_power.side_effect = enable_peripheral_power
    epb.disable_peripheral_power.side_effect = disable_peripheral_power
    epb.is_peripheral_power_on.side_effect = is_peripheral_power_on

    # --- Sound ---
    def enable_sound():
        context._state["sound_on"] = True

    def disable_sound():
        context._state["sound_on"] = False

    def is_sound_on():
        return context._state["sound_on"]

    epb.enable_sound.side_effect = enable_sound
    epb.disable_sound.side_effect = disable_sound
    epb.is_sound_on.side_effect = is_sound_on

    # --- Stimulus gain ---
    def set_stimulus_gain(gain):
        context._state["gain"] = gain
        context._state["gain_int"] = int(gain * 1023)

    def stimulus_gain():
        return context._state["gain"]

    epb.set_stimulus_gain.side_effect = set_stimulus_gain
    epb.stimulus_gain.side_effect = stimulus_gain

    # --- Stimulus frequency ---
    def set_stimulus_frequency(freq, tolerance=0.02):
        context._state["frequency"] = freq

    def stimulus_frequency():
        return context._state["frequency"]

    epb.set_stimulus_frequency.side_effect = set_stimulus_frequency
    epb.stimulus_frequency.side_effect = stimulus_frequency

    # --- Stimulus (combined) ---
    def set_stimulus(gain, freq_Hz, freq_tol=0.02):
        set_stimulus_gain(gain)
        set_stimulus_frequency(freq_Hz, freq_tol)

    epb.set_stimulus.side_effect = set_stimulus

    # --- Trigger source ---
    def set_trigger_source(source):
        context._state["trigger_source"] = source

    def get_trigger_source():
        return context._state["trigger_source"]

    epb.set_trigger_source.side_effect = set_trigger_source
    epb.get_trigger_source.side_effect = get_trigger_source

    # --- Scanning ---
    def scan(mode, *args):
        context._state["scan_mode"] = mode
        context._state["scanning"] = True
        if mode == "b":
            context._state["scan_state"] = "2D"
        elif mode == "m":
            context._state["scan_state"] = "1D"
        elif mode == "c":
            context._state["scan_state"] = "3D"

    def stop_scanning():
        context._state["scanning"] = False
        context._state["scan_state"] = "idle"

    def scan_state():
        return context._state["scan_state"]

    epb.scan.side_effect = scan
    epb.stop_scanning.side_effect = stop_scanning
    epb.scan_state.side_effect = scan_state

    # --- Audio sample collection ---
    def collect_audio_samples(num_samples, timeout=30.0):
        import numpy as np
        return np.zeros(num_samples)

    epb.collect_audio_samples.side_effect = collect_audio_samples
