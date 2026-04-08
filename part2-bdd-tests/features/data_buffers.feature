Feature: Data Buffer Measurement
  As a Tester, I want to measure data buffers from the EPB over a serial connection

  Scenario: Data buffers must be returned over the EPB connection
    Given the EPB is connected
    When audio samples are collected
    Then data buffers should be returned

  Scenario: Collect sound buffers with full configuration
    Given the EPB is connected
    And the trigger mode is set to "aux"
    And the stimulus gain is set to 0.5
    And the stimulus frequency is set to 1100
    And an M-Mode scan is performed with parameters 500, 500
    When sound buffers are collected with size 20000
    Then the sound buffer length should be greater than or equal to 20000
