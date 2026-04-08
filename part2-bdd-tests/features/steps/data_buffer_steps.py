from behave import given, when, then


@given('the trigger mode is set to "{source}"')
def step_set_trigger_mode(context, source):
    context.epb.set_trigger_source(source)


@when("audio samples are collected")
def step_collect_audio_samples(context):
    context.data_buffer = context.epb.collect_audio_samples(1000)


@then("data buffers should be returned")
def step_data_buffers_returned(context):
    assert context.data_buffer is not None, "Data buffer should not be None"
    assert len(context.data_buffer) > 0, "Data buffer should not be empty"


@when("sound buffers are collected with size {size:d}")
def step_collect_sound_buffers(context, size):
    context.data_buffer = context.epb.collect_audio_samples(size)


@then("the sound buffer length should be greater than or equal to {size:d}")
def step_sound_buffer_length_gte(context, size):
    assert len(context.data_buffer) >= size, (
        f"Expected buffer length >= {size}, got {len(context.data_buffer)}"
    )
