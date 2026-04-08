Feature: M-Mode Scan Configuration
  As a Tester, I want to configure the EPB to do M-Mode scanning

  Scenario: EPB is configurable to scan in M-Mode
    Given the EPB is connected
    When the EPB is configured to scan in M-Mode
    Then the EPB should be scanning in M-Mode

  Scenario: EPB reports back that it is scanning in M-Mode
    Given the EPB is connected
    When the EPB is configured to scan in M-Mode
    And the scan state is queried
    Then the EPB must report it is scanning in "1D"

  Scenario: M-Mode scan with parameters 512, 512 should succeed
    Given the EPB is connected
    When an M-Mode scan is performed with parameters 512, 512
    Then the M-Mode scan should be successful

  Scenario: Aborting an M-Mode scan should stop scanning
    Given the EPB is connected
    And the EPB is configured to scan in M-Mode
    When the scan is aborted
    Then the EPB should not be scanning
