from behave import when, then


@then("the output frequency should be configurable")
def step_output_frequency_configurable(context):
    context.epb.set_stimulus_frequency.assert_called()
    actual_freq = context.epb.stimulus_frequency()
    assert actual_freq > 0, "Frequency should be set to a positive value"


@when("the sound is set to ON")
def step_sound_on(context):
    context.epb.enable_sound()


@when("the sound is set to OFF")
def step_sound_off(context):
    context.epb.disable_sound()


@then("the sound should be on")
def step_sound_should_be_on(context):
    assert context.epb.is_sound_on(), "Sound should be on"


@then("the sound should be off")
def step_sound_should_be_off(context):
    assert not context.epb.is_sound_on(), "Sound should be off"
