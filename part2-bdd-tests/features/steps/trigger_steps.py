from behave import when, then


@when('the trigger source is set to "{source}"')
def step_set_trigger_source(context, source):
    context.epb.set_trigger_source(source)


@then('the EPB trigger source should be "{expected}"')
def step_trigger_source_should_be(context, expected):
    actual = context.epb.get_trigger_source()
    assert actual == expected, (
        f"Expected trigger source '{expected}', got '{actual}'"
    )
