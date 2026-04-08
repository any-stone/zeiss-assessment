Feature: B-Mode Scan Configuration
  As a Tester, I want to configure the EPB to scan in B-Mode

  Scenario: EPB is configurable to scan in B-Mode
    Given the EPB is connected
    When the EPB is configured to scan in B-Mode
    Then the EPB should be scanning in B-Mode

  Scenario: EPB reports back that it is scanning in B-Mode
    Given the EPB is connected
    When the EPB is configured to scan in B-Mode
    And the scan state is queried
    Then the EPB must report it is scanning in "2D"

  Scenario: B-Mode scan with parameters 500, 500, 520, 520 should succeed
    Given the EPB is connected
    When a B-Mode scan is performed with parameters 500, 500, 520, 520
    Then the B-Mode scan should be successful

  Scenario: Aborting a B-Mode scan should stop scanning
    Given the EPB is connected
    And the EPB is configured to scan in B-Mode
    When the scan is aborted
    Then the EPB should not be scanning
