//#include "config.h"     
//static u8 t = 0;

///*
//参数说明：
//转动方向：
//Clockwise 顺时针
//Nticlockwise 逆时针
//旋转速度：system_data.MotSpeedSet
//是否转动：system_data.turntable_en		//0：转盘停止 1：转动
//*/


//void mot_stop(void)
//{
//	MOT_Run(0,0,0);
//	system_data.turntable_en=0;
//}


//void mot_pwm_run(u8 direction, u8 Pwm)
//{
//	if(direction)	//顺时针
//	{
//		__HAL_TIM_SetCompare(&htim15, TIM_CHANNEL_2, 0);
//		__HAL_TIM_SetCompare(&htim15, TIM_CHANNEL_1, Pwm);
//	}
//	else			//逆时针
//	{
//		__HAL_TIM_SetCompare(&htim15, TIM_CHANNEL_2, Pwm);
//		__HAL_TIM_SetCompare(&htim15, TIM_CHANNEL_1, 0);
//	}
//}


//u8 TestSpeed=0;
//void MOT_Run(u8 Run_mode, u8 direction, u8 Run_level)
//{
//	if(Run_mode)			//马达工作
//	{
//		if(direction)	//顺时针
//		{
//			switch(Run_level)
//			{
//				case 0:mot_pwm_run(1,0);break;
//				case 1:mot_pwm_run(1,45);break;//2r
//				case 2:mot_pwm_run(1,55);break;//3r
//				case 3:mot_pwm_run(1,65);break;//3.5r
//				case 4:mot_pwm_run(1,78);break;//4r
//				case 5:mot_pwm_run(1,100);break;//5r
//			}
//		}
//		else			//逆时针
//		{
//			switch(Run_level)
//			{
//				case 0:mot_pwm_run(0,0);break;
//				case 1:mot_pwm_run(0,45);break;//2r
//				case 2:mot_pwm_run(0,55);break;//3r
//				case 3:mot_pwm_run(0,65);break;//3.5r
//				case 4:mot_pwm_run(0,78);break;//4r
//				case 5:mot_pwm_run(0,100);break;//5r
//			}
//		}
//	}
//	else					//马达停止
//	{
//		mot_pwm_run(1,0);
//	}
////	mot_pwm_run(1,0);//测试时打开
//}



//void mot_control(u8 pwm_duty,u8 dir)//0~10;
//{
//	switch(pwm_duty)
//	{
//		case 0: pwm_duty=0; break;
//		case 1: pwm_duty=7; break;
//		case 2: pwm_duty=8; break;
//		case 3: pwm_duty=9; break;
//		default:break;
//	}
//	  if(dir)
//		{
//					system_data.mot_pwm1_duty=0;
//					
//					system_data.mot_pwm2_duty=pwm_duty;			
//					if(pwm_duty==0){system_data.mot_run_state=0;t = 0;}
//					else{system_data.mot_run_state=1;}	

//		}
//		else
//		{

//					system_data.mot_pwm1_duty=pwm_duty;
//					system_data.mot_pwm2_duty=0;			
//					if(pwm_duty==0){system_data.mot_run_state=0;t = 0;}
//					else{system_data.mot_run_state=1;}			
//		}

//}

//void turntable_control(u8 en)
//{
//	MOT_Run(en,Clockwise, system_data.MotSpeedSet);
//}


