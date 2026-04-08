from behave import when, then


@when("the EPB is powered on")
def step_epb_powered_on(context):
    context.epb.enable_peripheral_power()


@when("the EPB is powered off")
def step_epb_powered_off(context):
    context.epb.disable_peripheral_power()


@then("the EPB should be on")
def step_epb_should_be_on(context):
    assert context.epb.is_peripheral_power_on(), "EPB should be powered on"


@then("the EPB should be off")
def step_epb_should_be_off(context):
    assert not context.epb.is_peripheral_power_on(), "EPB should be powered off"
