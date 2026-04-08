from behave import given, when, then


@given("the EPB is connected")
def step_epb_connected(context):
    assert context.epb is not None, "EPB should be connected"


@given("the stimulus gain is set to {gain:f}")
@when("the stimulus gain is set to {gain:f}")
def step_set_stimulus_gain(context, gain):
    context.epb.set_stimulus_gain(gain)


@given("the stimulus frequency is set to {freq:d}")
@when("the stimulus frequency is set to {freq:d}")
def step_set_stimulus_frequency(context, freq):
    context.epb.set_stimulus_frequency(freq)


@when("the stimulus frequency is set to {freq:d} with a tolerance of {tol:f}")
def step_set_stimulus_frequency_with_tolerance(context, freq, tol):
    context.epb.set_stimulus_frequency(freq, tolerance=tol)


@then("the output must have gain and frequency configurable")
def step_output_gain_and_freq_configurable(context):
    context.epb.set_stimulus_gain.assert_called()
    context.epb.set_stimulus_frequency.assert_called()


@then("the integer gain should be {expected_gain:d}")
def step_integer_gain_should_be(context, expected_gain):
    actual_gain_int = context._state["gain_int"]
    assert actual_gain_int == expected_gain, (
        f"Expected integer gain {expected_gain}, got {actual_gain_int}"
    )


@then("the frequency should be set to {freq:d} with a tolerance of {tol:f}")
def step_frequency_within_tolerance(context, freq, tol):
    actual_freq = context.epb.stimulus_frequency()
    assert abs(actual_freq - freq) <= freq * tol, (
        f"Expected frequency {freq} +/- {tol*100}%, got {actual_freq}"
    )
