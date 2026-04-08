Feature: Trigger Mode Configuration
  As a Tester, I want to configure the EPB to use different trigger modes

  Scenario: EPB supports AUX trigger configuration
    Given the EPB is connected
    When the trigger source is set to "aux"
    Then the EPB trigger source should be "aux"

  Scenario: EPB supports laser (SS) trigger configuration
    Given the EPB is connected
    When the trigger source is set to "ss"
    Then the EPB trigger source should be "ss"
