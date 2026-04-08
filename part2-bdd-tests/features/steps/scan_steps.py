from behave import given, when, then


# --- B-Mode steps ---

@when("the EPB is configured to scan in B-Mode")
@given("the EPB is configured to scan in B-Mode")
def step_configure_b_mode(context):
    context.epb.scan("b", (0, 0), (1, 1))


@then("the EPB should be scanning in B-Mode")
def step_should_be_scanning_b_mode(context):
    assert context._state["scan_mode"] == "b", "EPB should be in B-Mode"
    assert context._state["scanning"], "EPB should be scanning"


@when("a B-Mode scan is performed with parameters {x1:d}, {y1:d}, {x2:d}, {y2:d}")
def step_b_mode_scan_with_params(context, x1, y1, x2, y2):
    context.epb.scan("b", (x1, y1), (x2, y2))


@then("the B-Mode scan should be successful")
def step_b_mode_scan_successful(context):
    assert context._state["scanning"], "B-Mode scan should be active"
    assert context._state["scan_state"] == "2D", "Scan state should be 2D"


# --- M-Mode steps ---

@when("the EPB is configured to scan in M-Mode")
@given("the EPB is configured to scan in M-Mode")
def step_configure_m_mode(context):
    context.epb.scan("m", (512, 512))


@then("the EPB should be scanning in M-Mode")
def step_should_be_scanning_m_mode(context):
    assert context._state["scan_mode"] == "m", "EPB should be in M-Mode"
    assert context._state["scanning"], "EPB should be scanning"


@given("an M-Mode scan is performed with parameters {x:d}, {y:d}")
@when("an M-Mode scan is performed with parameters {x:d}, {y:d}")
def step_m_mode_scan_with_params(context, x, y):
    context.epb.scan("m", (x, y))


@then("the M-Mode scan should be successful")
def step_m_mode_scan_successful(context):
    assert context._state["scanning"], "M-Mode scan should be active"
    assert context._state["scan_state"] == "1D", "Scan state should be 1D"


# --- Shared scan steps ---

@when("the scan state is queried")
def step_query_scan_state(context):
    context.last_scan_state = context.epb.scan_state()


@then('the EPB must report it is scanning in "{mode}"')
def step_report_scan_mode(context, mode):
    assert context.last_scan_state == mode, (
        f"Expected scan state '{mode}', got '{context.last_scan_state}'"
    )


@when("the scan is aborted")
def step_abort_scan(context):
    context.epb.stop_scanning()


@then("the EPB should not be scanning")
def step_should_not_be_scanning(context):
    assert not context._state["scanning"], "EPB should not be scanning"
