Feature: Peripheral Power Control
  As a Tester, I want to control the peripheral power

  Scenario: EPB should be on when powered on
    Given the EPB is connected
    When the EPB is powered on
    Then the EPB should be on

  Scenario: EPB should be off when powered off
    Given the EPB is connected
    When the EPB is powered off
    Then the EPB should be off
