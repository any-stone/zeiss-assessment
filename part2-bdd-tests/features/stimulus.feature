Feature: Stimulus Frequency and Gain Configuration
  As a Tester, I want to configure the stimulus frequency and gain

  Scenario: Configure stimulus gain and frequency
    Given the EPB is connected
    When the stimulus gain is set to 0.5
    And the stimulus frequency is set to 1100
    Then the output must have gain and frequency configurable

  Scenario: Stimulus gain set to 0.5 should have an integer gain of 511
    Given the EPB is connected
    When the stimulus gain is set to 0.5
    Then the integer gain should be 511

  Scenario: Frequency set to 1100 should be within tolerance
    Given the EPB is connected
    When the stimulus frequency is set to 1100 with a tolerance of 0.01
    Then the frequency should be set to 1100 with a tolerance of 0.01
