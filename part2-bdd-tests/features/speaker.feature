Feature: Speaker Frequency Configuration
  As a Tester, I want to configure the speaker frequency

  Scenario: Output must be configurable to any frequency in the AFR
    Given the EPB is connected
    When the stimulus frequency is set to 1100
    Then the output frequency should be configurable

  Scenario: Sound set to ON should power the sound on
    Given the EPB is connected
    When the sound is set to ON
    Then the sound should be on

  Scenario: Sound set to OFF should power the sound off
    Given the EPB is connected
    When the sound is set to OFF
    Then the sound should be off
