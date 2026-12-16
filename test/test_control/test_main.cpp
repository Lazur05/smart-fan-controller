#include "control.h"
#include <unity.h>
#include <math.h>

void setUp() {}
void tearDown() {}

// Fan test

void test_fan_stays_off_below_hysteresis_when_stopped()
{
    // SP = 25, histereza 1.0 -> wentylator stoi, temp 25.5 jest w strefie martwej
    TEST_ASSERT_EQUAL_UINT8(0, calculateFanPwm(25.5f, 25, false));
}

void test_fan_max_speed_when_sensor_fails()
{
    TEST_ASSERT_EQUAL_UINT8(FAN_PWM_MAX, calculateFanPwm(NAN, 25, false));
}

void test_fan_keeps_running_inside_hysteresis()
{
    uint8_t pwm = calculateFanPwm(25.5f, 25, true);
    TEST_ASSERT_GREATER_THAN_UINT8(0, pwm);
}

void test_fan_stops_on_setpoint()
{
    TEST_ASSERT_EQUAL_UINT8(0, calculateFanPwm(25.0f, 25, true));
}

void test_fan_running_slowly_just_above_setpoint()
{
    uint8_t pwm = calculateFanPwm(25.1f, 25, true);
    TEST_ASSERT_UINT8_WITHIN(5, FAN_PWM_MIN, pwm);
}

void test_no_overload_while_big_surplus()
{
    TEST_ASSERT_EQUAL_UINT8(FAN_PWM_MAX, calculateFanPwm(40, 25, true));
}

// SystemState test

void test_state_is_fault_when_temperature_unknown()
{
    SystemState s = determineState(NAN, 25, 255);
    TEST_ASSERT_TRUE(s == SystemState::FAULT);
}

void test_state_is_alarm_when_temp_more_than_setpoint()
{
    SystemState s = determineState(25.0f, 20, FAN_PWM_MAX);
    TEST_ASSERT_TRUE(s == SystemState::ALARM);
}

void test_state_is_warn_when_fan_running_below_alarm()
{
    SystemState s = determineState(20.0f, 21, FAN_PWM_MIN);
    TEST_ASSERT_TRUE(s == SystemState::WARN);
}

void test_state_is_ok_when_fan_stops()
{
    SystemState s = determineState(20.0f, 20, 0);
    TEST_ASSERT_TRUE(s == SystemState::OK);
}

// Buzzer test
void test_not_buzzing_when_state_is_ok_and_warn()
{
    TEST_ASSERT_FALSE(isBuzzerOn(SystemState::OK, ALARM_BEEP_PERIOD_MS));
    TEST_ASSERT_FALSE(isBuzzerOn(SystemState::WARN, ALARM_BEEP_PERIOD_MS));
}

void test_buzzing_when_alarm()
{
    TEST_ASSERT_TRUE(isBuzzerOn(SystemState::ALARM, 0));
    TEST_ASSERT_TRUE(isBuzzerOn(SystemState::ALARM, ALARM_BEEP_ON_MS - 1));
    TEST_ASSERT_FALSE(isBuzzerOn(SystemState::ALARM, ALARM_BEEP_ON_MS));
    TEST_ASSERT_TRUE(isBuzzerOn(SystemState::ALARM, ALARM_BEEP_PERIOD_MS));
}

void test_buzzing_when_fault()
{
    TEST_ASSERT_TRUE(isBuzzerOn(SystemState::FAULT, 0));
    TEST_ASSERT_TRUE(isBuzzerOn(SystemState::FAULT, FAULT_BEEP_ON_MS - 1));
    TEST_ASSERT_FALSE(isBuzzerOn(SystemState::FAULT, FAULT_BEEP_ON_MS));
    TEST_ASSERT_TRUE(isBuzzerOn(SystemState::FAULT, FAULT_BEEP_PERIOD_MS));
}

int main()
{
    UNITY_BEGIN();
    // fanPwm
    RUN_TEST(test_fan_stays_off_below_hysteresis_when_stopped);
    RUN_TEST(test_fan_max_speed_when_sensor_fails);
    RUN_TEST(test_fan_keeps_running_inside_hysteresis);
    RUN_TEST(test_fan_stops_on_setpoint);
    RUN_TEST(test_fan_running_slowly_just_above_setpoint);
    RUN_TEST(test_no_overload_while_big_surplus);

    // SystemState
    RUN_TEST(test_state_is_fault_when_temperature_unknown);
    RUN_TEST(test_state_is_alarm_when_temp_more_than_setpoint);
    RUN_TEST(test_state_is_warn_when_fan_running_below_alarm);
    RUN_TEST(test_state_is_ok_when_fan_stops);

    // Buzzer
    RUN_TEST(test_not_buzzing_when_state_is_ok_and_warn);
    RUN_TEST(test_buzzing_when_alarm);
    RUN_TEST(test_buzzing_when_fault);
    return UNITY_END();
}