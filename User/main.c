#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "LED.h"
#include "Timer.h"
#include "Key.h"
#include "RP.h"
#include "Motor.h"
#include "Encoder.h"
#include "Serial.h"
#include "AD.h"
#include "PID.h"

#define CENTER_ANGLE 2090
#define CENTER_RANGE 500	
#define START_PWM 35
#define START_COUNT 100
uint16_t KeyNum;
static uint16_t RunState;

uint16_t Angle;
int16_t Speed,Location;

PID_t AnglePID = {
	.Target = CENTER_ANGLE,
	
	.Kp = 0.3,
	.Ki = 0.01,
	.Kd = 0.4,
	
	.OutMax = 100,
	.OutMin = -100,
};

PID_t LocationPID = {
	.Target = 0,
	
	.Kp = 0.4,
	.Ki = 0.00,
	.Kd = 4,
	
	.OutMax = 100,
	.OutMin = -100,
};
int main(void)
{
	OLED_Init();		
	LED_Init();			
	Key_Init();			
	RP_Init();			
	Motor_Init();		
	Encoder_Init();		
	Serial_Init();		
	AD_Init();			
	Timer_Init();		//定时器初始化，定时中断时间1ms
	
	while (1)
	{
		KeyNum = Key_GetNum();
		if(KeyNum == 1)
		{
			if(RunState == 0)
			{
				RunState = 21;
			}
			else
			{
				RunState = 0;
			}
		}
		else if(KeyNum == 2)
		{
			LocationPID.Target += 408;
			if(LocationPID.Target > 4080)
			{
				LocationPID.Target = 4080;
			}
		}
		else if(KeyNum == 3)
		{
			LocationPID.Target -= 408;
			if(LocationPID.Target < -4080)
			{
				LocationPID.Target = -4080;
			}
		}
		
			
		
//		LocationPID.Kp = RP_GetValue(1) / 4095.0 * 1;				//修改角度环Kp，调整范围：0~1
//		LocationPID.Ki = RP_GetValue(2) / 4095.0 * 1;				//修改角度环Ki，调整范围：0~1
//		LocationPID.Kd = RP_GetValue(3) / 4095.0 * 1;				//修改角度环Kd，调整范围：0~1
		
		
		if(RunState == 4)
		{
			LED_ON();
		}
		else
		{
			LED_OFF();
		}
		
		OLED_Printf(42, 0, OLED_6X8, "%02d", RunState);			//显示运行状态，便于调试
		
		OLED_Printf(0, 0, OLED_6X8, "Angle");							//OLED左侧显示静态字符串Angel
		OLED_Printf(0, 12, OLED_6X8, "Kp:%05.3f", AnglePID.Kp);			//显示Kp
		OLED_Printf(0, 20, OLED_6X8, "Ki:%05.3f", AnglePID.Ki);			//显示Ki
		OLED_Printf(0, 28, OLED_6X8, "Kd:%05.3f", AnglePID.Kd);			//显示Kd
		OLED_Printf(0, 40, OLED_6X8, "Tar:%04.0f", AnglePID.Target);	//显示目标值
		OLED_Printf(0, 48, OLED_6X8, "Act:%04d", Angle);	//显示实际值，使用Angle而不是AnglePID.Actual，可以实现PID程序停止运行时仍然刷新实际值
		OLED_Printf(0, 56, OLED_6X8, "Out:%+04.0f", AnglePID.Out);		//显示输出值
		
		OLED_Printf(64, 0, OLED_6X8, "Location");						//OLED右侧显示静态字符串Location
		OLED_Printf(64, 12, OLED_6X8, "Kp:%05.3f", LocationPID.Kp);		//显示Kp
		OLED_Printf(64, 20, OLED_6X8, "Ki:%05.3f", LocationPID.Ki);		//显示Ki
		OLED_Printf(64, 28, OLED_6X8, "Kd:%05.3f", LocationPID.Kd);		//显示Kd
		OLED_Printf(64, 40, OLED_6X8, "Tar:%+05.0f", LocationPID.Target);	//显示目标值
		OLED_Printf(64, 48, OLED_6X8, "Act:%+05d", Location);	//显示实际值，使用Location而不是LocationPID.Actual，可以实现PID程序停止运行时仍然刷新实际值
		OLED_Printf(64, 56, OLED_6X8, "Out:%+04.0f", LocationPID.Out);	//显示输出值
		
		OLED_Update();	//OLED更新，调用显示函数后必须调用此函数更新，否则显示的内容不会更新到OLED上
	}
}



void TIM1_UP_IRQHandler(void)
{
	static uint16_t Count0 = 0,Count1 = 0,Count2 = 0,CountCheck = 0;
	static int16_t Angle0 = 0, Angle1 = 0,Angle2 = 0;
	
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		Key_Tick();
	
		Angle = AD_GetValue();
		Speed = Encoder_Get();
		Location += Speed;
		
		if(RunState == 0)
		{
			Motor_SetPWM(0);
		}
		else if(RunState == 1)
		{
			CountCheck ++;
			if(CountCheck >= 40)
			{
				CountCheck = 0;
				
				Angle2 = Angle1;
				Angle1 = Angle0;
				Angle0 = Angle;
				
				if(Angle0 >= CENTER_ANGLE + CENTER_RANGE
				&& Angle1 >= CENTER_ANGLE + CENTER_RANGE
				&& Angle2 >= CENTER_ANGLE + CENTER_RANGE
				&& Angle1 < Angle0 && Angle1 < Angle2)
				{
					RunState = 21;
				}
				else if(Angle0 <= CENTER_ANGLE - CENTER_RANGE
				&& Angle1 <= CENTER_ANGLE - CENTER_RANGE
				&& Angle2 <= CENTER_ANGLE - CENTER_RANGE
				&& Angle1 >	Angle0 && Angle1 > Angle2)
				{
					RunState = 31;
				}
				else if(Angle0 > CENTER_ANGLE - CENTER_RANGE
					&& Angle0 < CENTER_ANGLE + CENTER_RANGE
					&& Angle1 > CENTER_ANGLE - CENTER_RANGE
					&& Angle1 < CENTER_ANGLE + CENTER_RANGE)
				{
					Location = 0;
					AnglePID.ErrorInt = 0;
					LocationPID.ErrorInt  =0;
					RunState = 4;
				}
			}
			
			
		}
		else if(RunState == 21)
		{
			Motor_SetPWM(START_PWM);
			Count0 = START_COUNT;
			RunState = 22;
		}
		else if(RunState == 22)
		{
			Count0 --;
			if(Count0 <= 0)
			{
				RunState = 23;
			}
		}
		else if(RunState == 23)
		{
			Motor_SetPWM(-START_PWM);
			Count0 = START_COUNT;
			RunState = 24;
		}
		else if(RunState == 24)
		{
			Count0 --;
			if(Count0 <= 0)
			{
				Motor_SetPWM(0);
				RunState = 1;
			}
		}
		else if(RunState == 31)
		{
			Motor_SetPWM(-START_PWM);
			Count0 = START_COUNT;
			RunState = 32;
		}
		else if(RunState == 32)
		{
			Count0 --;
			if(Count0 <= 0)
			{
				RunState = 33;
			}
		}
		else if(RunState == 33)
		{
			Motor_SetPWM(START_PWM);
			Count0 = START_COUNT;
			RunState = 34;
		}
		else if(RunState == 34)
		{
			Count0 --;
			if(Count0 <= 0)
			{
				Motor_SetPWM(0);
				RunState = 1;
			}
		}
		else if(RunState == 4)
		{
			Count0++;
			if(Count0 >= 40)
			{
				if(Angle >= CENTER_ANGLE + CENTER_RANGE || Angle <= CENTER_ANGLE - CENTER_RANGE)
				{
					RunState = 0;
				}
			}
			Count1++;
			if(Count1 >= 5)
			{
				Count1 = 0;
				
				AnglePID.Actual = Angle;
				PID_Update(&AnglePID);
				Motor_SetPWM(AnglePID.Out);	
			}
			
			Count2++;
			if(Count2 >= 50)
			{
				Count2 = 0;
				
				LocationPID.Actual = Location;
				PID_Update(&LocationPID);
				AnglePID.Target = CENTER_ANGLE - LocationPID.Out;
			}
		}
		
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
	
}
