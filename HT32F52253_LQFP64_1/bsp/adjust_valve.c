#include "config.h"

static u8 t = 0;
u8 AdjustValveRunFlag = 0;
u8 Adjust_valve_Init_flag = 0;
u8 Count2 = 0;
u8 Count3 = 0;
u8 DierctorFlag = 0;
volatile u8 AdjustValveDriveCommand = 0;
volatile u8 AdjustValveDriveDuty = 0;
volatile u8 AdjustValveMinLimitLevel = 1;
volatile u8 AdjustValveMaxLimitLevel = 1;
volatile u8 AdjustValveLimitCycleEnabled = 1;
volatile u8 AdjustValveLimitCycleDirection = adjust_mot_dir_ccw;
volatile u32 AdjustValveLimitCycleReversalCount = 0;
volatile u16 AdjustValveHallPulsePosition = 170U;
volatile u16 AdjustValveCalibratedPulseMax = 170U;
volatile u16 AdjustValveCalibrationPulseCount = 0;
volatile u8 AdjustValvePositionCalibrated = 0;
volatile u16 AdjustValvePidOutput = 0;
volatile u16 AdjustValvePidTargetPulse = 170U;
volatile u16 AdjustValveStartupPulseCount = 0;
volatile u8 AdjustValvePeriodicCalibrationActive = 0;
volatile u32 AdjustValvePeriodicCalibrationElapsedMs = 0;
volatile u32 AdjustValvePeriodicCalibrationCount = 0;

#define ADJUST_VALVE_CONTROL_DUTY  70U
#define ADJUST_VALVE_POSITION_MAX_DEGREE  270U
#define ADJUST_VALVE_PID_OPEN_PULSE  83U
#define ADJUST_VALVE_PID_CLOSE_PULSE  170U
#define ADJUST_VALVE_PID_MAX_OUTPUT  100U
#define ADJUST_VALVE_PID_POSITION_DEADBAND  1U
#define ADJUST_VALVE_TASK_PERIOD_MS  100UL
#define ADJUST_VALVE_PERIODIC_CALIBRATION_MS  (10UL * 60UL * 1000UL)

static u8 AdjustValvePreviousWorkState = 0xFFU;

static void adjust_valve_update_position_from_pulse(void)
{
	if(AdjustValveHallPulsePosition <= ADJUST_VALVE_PID_OPEN_PULSE)
	{
		system_data.adjust_valve_position_value = ADJUST_VALVE_POSITION_MAX_DEGREE;
	}
	else if(AdjustValveHallPulsePosition >= ADJUST_VALVE_PID_CLOSE_PULSE)
	{
		system_data.adjust_valve_position_value = 0U;
	}
	else
	{
		system_data.adjust_valve_position_value =
			((u32)(ADJUST_VALVE_PID_CLOSE_PULSE - AdjustValveHallPulsePosition) *
			 ADJUST_VALVE_POSITION_MAX_DEGREE +
			 ((ADJUST_VALVE_PID_CLOSE_PULSE - ADJUST_VALVE_PID_OPEN_PULSE) / 2U)) /
			(ADJUST_VALVE_PID_CLOSE_PULSE - ADJUST_VALVE_PID_OPEN_PULSE);
	}
}

static u8 adjust_valve_limit_duty(u8 pwm_duty)
{
	if(pwm_duty > 0 && pwm_duty <= 10)
	{
		pwm_duty *= 10;
	}
	if(pwm_duty > 100)
	{
		return 100;
	}
	return pwm_duty;
}

static void adjust_valve_drive_stop(void)
{
	AdjustValveDriveCommand = 0;
	AdjustValveDriveDuty = 0;
	/* Disconnect both PWM outputs before forcing the bridge inputs low. */
	SCTM2_DisablePWMOutput(0);
	SCTM3_DisablePWMOutput(0);
	GPIO_ClearOutBits(HT_GPIOB, GPIO_PIN_10);
	GPIO_ClearOutBits(HT_GPIOB, GPIO_PIN_11);
}

static void adjust_valve_drive_cw(u8 pwm_duty)
{
	pwm_duty = adjust_valve_limit_duty(pwm_duty);
	AdjustValveDriveCommand = 1;
	AdjustValveDriveDuty = pwm_duty;
	/* Hardware forward/open direction: PB10/SCTM2 PWM. */
	SCTM3_DisablePWMOutput(0);
	GPIO_ClearOutBits(HT_GPIOB, GPIO_PIN_11);
	SCTM2_EnablePWMOutput();
	SCTM2_SetOnduty(pwm_duty);
}

static void adjust_valve_drive_ccw(u8 pwm_duty)
{
	pwm_duty = adjust_valve_limit_duty(pwm_duty);
	AdjustValveDriveCommand = 2;
	AdjustValveDriveDuty = pwm_duty;
	/* Hardware reverse/close direction: PB11/SCTM3 PWM. */
	SCTM2_DisablePWMOutput(0);
	GPIO_ClearOutBits(HT_GPIOB, GPIO_PIN_10);
	SCTM3_EnablePWMOutput();
	SCTM3_SetOnduty(pwm_duty);
}

void AdjustValveLimitCycleTask(void)
{
	u8 min_limit = (u8)adjust_valve_min_flag;
	u8 max_limit = (u8)adjust_valve_max_flag;
	u16 pid_output;
	u16 target_pulse;

	AdjustValveMinLimitLevel = min_limit;
	AdjustValveMaxLimitLevel = max_limit;

	if(AdjustValveLimitCycleEnabled == 0U)
	{
		return;
	}

	if(AdjustValvePreviousWorkState != (u8)SystemWorkState)
	{
		AdjustValvePeriodicCalibrationActive = 0U;
		AdjustValvePeriodicCalibrationElapsedMs = 0UL;
		if(SystemWorkState == WorkStartUp)
		{
			AdjustValveStartupPulseCount = 0U;
			AdjustValveCalibrationPulseCount = 0U;
			AdjustValvePositionCalibrated = 0U;
		}
		AdjustValvePreviousWorkState = (u8)SystemWorkState;
	}

	if((min_limit == 0U) && (max_limit == 0U))
	{
		adjust_valve_stop();
		return;
	}

	if(SystemWorkState == WorkStartUp)
	{
		AdjustValveLimitCycleDirection = adjust_mot_dir_cw;
		if(max_limit == 0U)
		{
			AdjustValveHallPulsePosition = ADJUST_VALVE_PID_OPEN_PULSE;
			AdjustValveCalibrationPulseCount = AdjustValveStartupPulseCount;
			AdjustValvePositionCalibrated = 1U;
			adjust_valve_update_position_from_pulse();
			adjust_valve_stop();
			return;
		}
		if(AdjustValveDriveCommand == 2U)
		{
			AdjustValveLimitCycleReversalCount++;
		}
		AdjustValveRunFlag = 1;
		system_data.adjust_valve_run_state = 1;
		adjust_valve_drive_cw(ADJUST_VALVE_CONTROL_DUTY);
	}
	else if(SystemWorkState == WorkRun)
	{
		if(AdjustValvePositionCalibrated == 0U)
		{
			/* If Run is entered without StartUp homing, close to a known endpoint first. */
			if(min_limit == 0U)
			{
				AdjustValveHallPulsePosition = ADJUST_VALVE_PID_CLOSE_PULSE;
				AdjustValvePositionCalibrated = 1U;
				adjust_valve_update_position_from_pulse();
				adjust_valve_stop();
				return;
			}
			if(AdjustValveDriveCommand == 1U)
			{
				AdjustValveLimitCycleReversalCount++;
			}
			AdjustValveLimitCycleDirection = adjust_mot_dir_ccw;
			AdjustValveRunFlag = 1;
			system_data.adjust_valve_run_state = 2;
			adjust_valve_drive_ccw(ADJUST_VALVE_CONTROL_DUTY);
			return;
		}

		if(AdjustValvePeriodicCalibrationActive == 0U)
		{
			if(AdjustValvePeriodicCalibrationElapsedMs < ADJUST_VALVE_PERIODIC_CALIBRATION_MS)
			{
				AdjustValvePeriodicCalibrationElapsedMs += ADJUST_VALVE_TASK_PERIOD_MS;
			}
			if(AdjustValvePeriodicCalibrationElapsedMs >= ADJUST_VALVE_PERIODIC_CALIBRATION_MS)
			{
				AdjustValvePeriodicCalibrationActive = 1U;
			}
		}

		if(AdjustValvePeriodicCalibrationActive != 0U)
		{
			/* Force the valve to the known open endpoint before resuming PID positioning. */
			AdjustValveLimitCycleDirection = adjust_mot_dir_cw;
			if(max_limit == 0U)
			{
				AdjustValveHallPulsePosition = ADJUST_VALVE_PID_OPEN_PULSE;
				AdjustValvePositionCalibrated = 1U;
				AdjustValvePeriodicCalibrationActive = 0U;
				AdjustValvePeriodicCalibrationElapsedMs = 0UL;
				AdjustValvePeriodicCalibrationCount++;
				adjust_valve_update_position_from_pulse();
				adjust_valve_stop();
				return;
			}
			if(AdjustValveDriveCommand == 2U)
			{
				AdjustValveLimitCycleReversalCount++;
			}
			AdjustValveRunFlag = 1U;
			system_data.adjust_valve_run_state = 1U;
			adjust_valve_drive_cw(ADJUST_VALVE_CONTROL_DUTY);
			return;
		}

		PID_Control();
		pid_output = iTemp;
		if(pid_output > ADJUST_VALVE_PID_MAX_OUTPUT)
		{
			pid_output = ADJUST_VALVE_PID_MAX_OUTPUT;
		}
		AdjustValvePidOutput = pid_output;
		target_pulse = (u16)(ADJUST_VALVE_PID_CLOSE_PULSE -
			(((u32)pid_output * (ADJUST_VALVE_PID_CLOSE_PULSE - ADJUST_VALVE_PID_OPEN_PULSE) + 50U) /
			 ADJUST_VALVE_PID_MAX_OUTPUT));
		AdjustValvePidTargetPulse = target_pulse;
		system_data.adjust_valve_position_set = (u16)
			(((u32)(ADJUST_VALVE_PID_CLOSE_PULSE - target_pulse) *
			  ADJUST_VALVE_POSITION_MAX_DEGREE +
			  ((ADJUST_VALVE_PID_CLOSE_PULSE - ADJUST_VALVE_PID_OPEN_PULSE) / 2U)) /
			 (ADJUST_VALVE_PID_CLOSE_PULSE - ADJUST_VALVE_PID_OPEN_PULSE));

		if(AdjustValveHallPulsePosition + ADJUST_VALVE_PID_POSITION_DEADBAND < target_pulse)
		{
			/* Reverse/close direction increases the 83..170 position coordinate. */
			AdjustValveLimitCycleDirection = adjust_mot_dir_ccw;
			if(min_limit == 0U)
			{
				AdjustValveHallPulsePosition = ADJUST_VALVE_PID_CLOSE_PULSE;
				adjust_valve_update_position_from_pulse();
				adjust_valve_stop();
				return;
			}
			if(AdjustValveDriveCommand == 1U)
			{
				AdjustValveLimitCycleReversalCount++;
			}
			AdjustValveRunFlag = 1;
			system_data.adjust_valve_run_state = 2;
			adjust_valve_drive_ccw(ADJUST_VALVE_CONTROL_DUTY);
		}
		else if(AdjustValveHallPulsePosition > target_pulse + ADJUST_VALVE_PID_POSITION_DEADBAND)
		{
			/* Forward/open direction decreases the 83..170 position coordinate. */
			AdjustValveLimitCycleDirection = adjust_mot_dir_cw;
			if(max_limit == 0U)
			{
				AdjustValveHallPulsePosition = ADJUST_VALVE_PID_OPEN_PULSE;
				adjust_valve_update_position_from_pulse();
				adjust_valve_stop();
				return;
			}
			if(AdjustValveDriveCommand == 2U)
			{
				AdjustValveLimitCycleReversalCount++;
			}
			AdjustValveRunFlag = 1;
			system_data.adjust_valve_run_state = 1;
			adjust_valve_drive_cw(ADJUST_VALVE_CONTROL_DUTY);
		}
		else
		{
			adjust_valve_stop();
		}
	}
	else
	{
		/* All non-heating states actively close the regulating valve. */
		AdjustValveLimitCycleDirection = adjust_mot_dir_ccw;
		if(min_limit == 0U)
		{
			AdjustValveHallPulsePosition = ADJUST_VALVE_PID_CLOSE_PULSE;
			AdjustValvePositionCalibrated = 1U;
			adjust_valve_update_position_from_pulse();
			adjust_valve_stop();
			return;
		}
		if(AdjustValveDriveCommand == 1U)
		{
			AdjustValveLimitCycleReversalCount++;
		}
		AdjustValveRunFlag = 1;
		system_data.adjust_valve_run_state = 2;
		adjust_valve_drive_ccw(ADJUST_VALVE_CONTROL_DUTY);
	}
}

void Adjust_Valve_Close(void)
{
	if(adjust_valve_min_flag == 0)
	{
		ResetFlag = 0;
		adjust_valve_stop();
		ResetCount1 = 0;
		ResetCount = 0;
		ResetErrCount = 0;
		system_data.adjust_valve_position_value = adjust_valve_position_min;
	}
	else
	{
		AdjustValveRunFlag = 1;
		ResetErrCount++;
		if(ResetErrCount > 10 * 10)
		{
			ResetErrCount = 0;
		}
		adjust_valve_ccw(adjust_mot_speed_percent);
	}
}

void adjust_valve_pwm1_control(u8 pwm_duty)
{
	adjust_valve_drive_ccw(pwm_duty);
}

void adjust_valve_pwm2_control(u8 pwm_duty)
{
	adjust_valve_drive_cw(pwm_duty);
}

void adjust_valve_stop(void)
{
	AdjustValveRunFlag = 0;
	t = 0;
	adjust_valve_drive_stop();
	system_data.adjust_valve_run_state = 0;
}

void adjust_valve_cw(u8 pwm_duty)
{
	if(AdjustValveLimitCycleEnabled != 0U)
	{
		AdjustValveLimitCycleTask();
		return;
	}

	if(adjust_valve_max_flag == 0)
	{
		system_data.adjust_valve_position_value = adjust_valve_position_max;
		adjust_valve_stop();
		return;
	}

	AdjustValveRunFlag = 1;
	system_data.adjust_valve_run_state = 1;
	adjust_valve_drive_cw(pwm_duty);
}

void adjust_valve_ccw(u8 pwm_duty)
{
	if(AdjustValveLimitCycleEnabled != 0U)
	{
		AdjustValveLimitCycleTask();
		return;
	}

	if(adjust_valve_min_flag == 0)
	{
		system_data.adjust_valve_position_value = adjust_valve_position_min;
		adjust_valve_stop();
		return;
	}

	AdjustValveRunFlag = 1;
	system_data.adjust_valve_run_state = 2;
	adjust_valve_drive_ccw(pwm_duty);
}

void adjust_valve_init(void)
{
	uint16_t i;

	if(AdjustValveLimitCycleEnabled != 0U)
	{
		AdjustValveLimitCycleTask();
		return;
	}

	for(i = 0; i < 1000; i++)
	{
		if(adjust_valve_max_flag == 0)
		{
			adjust_valve_stop();
			system_data.adjust_valve_position_value = adjust_valve_position_max;
			Adjust_valve_Init_flag = 1;
			break;
		}

		system_data.adjust_valve_position_set = 2650;
		adjust_valve_cw(adjust_mot_speed_percent);
	}
}

void adjust_valve_control(u8 pwm_duty, u8 dir, u16 set_position)
{
	if(pwm_duty == 0)
	{
		adjust_valve_stop();
		return;
	}

	if(dir)
	{
		if(adjust_valve_max_flag == 0)
		{
			system_data.adjust_valve_position_value = adjust_valve_position_max;
			adjust_valve_stop();
			return;
		}

		if(abs((int)system_data.adjust_valve_position_value - (int)set_position) <= 20)
		{
			adjust_valve_stop();
			return;
		}

		adjust_valve_cw(pwm_duty);
	}
	else
	{
		if(adjust_valve_min_flag == 0)
		{
			system_data.adjust_valve_position_value = adjust_valve_position_min;
			adjust_valve_stop();
			return;
		}

		if(abs((int)system_data.adjust_valve_position_value - (int)set_position) <= 20)
		{
			adjust_valve_stop();
			return;
		}

		adjust_valve_ccw(pwm_duty);
	}
}

void adjust_valve_open_value(uint16_t value)
{
	if(AdjustValveLimitCycleEnabled != 0U)
	{
		AdjustValveLimitCycleTask();
		return;
	}

	if(value > system_data.adjust_valve_position_value + 50)
	{
		adjust_valve_control(adjust_mot_speed_percent, adjust_mot_dir_cw, value);
	}
	else if(value + 50 < system_data.adjust_valve_position_value)
	{
		adjust_valve_control(adjust_mot_speed_percent, adjust_mot_dir_ccw, value);
	}
	else
	{
		adjust_valve_stop();
	}
}

void adjust_valve_feedback_detect(void)
{
	u32 position_max = adjust_valve_position_max;

	if(AdjustValveLimitCycleEnabled != 0U)
	{
		if(system_data.adjust_valve_run_state == 1U)
		{
			DierctorFlag = 1;
			Count3++;
			if((SystemWorkState == WorkStartUp) &&
			   (AdjustValvePositionCalibrated == 0U))
			{
				if(AdjustValveStartupPulseCount < 0xFFFFU)
				{
					AdjustValveStartupPulseCount++;
				}
			}
			else if((AdjustValvePositionCalibrated != 0U) &&
			        (AdjustValveHallPulsePosition > ADJUST_VALVE_PID_OPEN_PULSE))
			{
				AdjustValveHallPulsePosition--;
			}
		}
		else if(system_data.adjust_valve_run_state == 2U)
		{
			DierctorFlag = 0;
			Count2++;
			if((AdjustValvePositionCalibrated != 0U) &&
			   (AdjustValveHallPulsePosition < ADJUST_VALVE_PID_CLOSE_PULSE))
			{
				AdjustValveHallPulsePosition++;
			}
		}

		if(AdjustValvePositionCalibrated != 0U)
		{
			adjust_valve_update_position_from_pulse();
		}
		return;
	}

	if(system_data.adjust_valve_run_state == 1)
	{
		DierctorFlag = 1;
		Count3++;
		if(system_data.adjust_valve_position_value < position_max)
		{
			system_data.adjust_valve_position_value++;
		}
	}
	else if(system_data.adjust_valve_run_state == 2)
	{
		Count2++;
		DierctorFlag = 0;
		if(system_data.adjust_valve_position_value > adjust_valve_position_min)
		{
			system_data.adjust_valve_position_value--;
		}
	}
	else if(system_data.adjust_valve_run_state == 0)
	{
		if(DierctorFlag)
		{
			if(system_data.adjust_valve_position_value < position_max)
			{
				Count3++;
				system_data.adjust_valve_position_value++;
			}
		}
		else
		{
			if(system_data.adjust_valve_position_value > adjust_valve_position_min)
			{
				Count2++;
				system_data.adjust_valve_position_value--;
			}
		}
	}
}

u16 Adjust_Valve_Val(u8 channel)
{
	(void)channel;
	return 1;
}

void Adjust_Valve_Detect(void)
{
	static u16 ValveCurrent;
	static u16 AdjustValveErrCount = 0;

	ValveCurrent = Adjust_Valve_Val(1);

	if(AdjustValveRunFlag)
	{
		if(ValveCurrent <= 0)
		{
			AdjustValveErrCount++;
			if(AdjustValveErrCount > 30)
			{
				AdjustValveErrCount = 0;
			}
		}
		else
		{
			AdjustValveErrCount = 0;
		}
	}
}
