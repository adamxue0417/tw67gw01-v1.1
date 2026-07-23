#include "config.h"
u32 HX711_Buffer;
u32 Weight_Maopi;
u32 Weight_Shiwu;
u8  Flag_Error=0;
//校准参数
//因为不同的传感器特性曲线不是很一致，因此，每一个传感器需要矫正这里这个参数才能使测量值很准确。
//当发现测试出来的重量偏大时，增加该数值。
//如果测试出来的重量偏小时，减小改数值。
//该值可以为小数
#define GapValue 106.5

//u32 HX711_Read(void)	//增益128
//{
////	unsigned long count; 
////	unsigned char i; 
////  DOUT_HX711_H;//HX711_DOUT=1; 
////	delay_1us(1);
////  SCK_HX711_L;//HX711_SCK=0; 
////  count=0; 
////  while(DOUT_HX711); 
////  for(i=0;i<24;i++)
////	{ 
////	  SCK_HX711_H;//HX711_SCK=1; 
////	  count=count<<1; 
////		delay_1us(1);
////		SCK_HX711_L;//HX711_SCK=0; 
////	  if(DOUT_HX711)
////		count++; 
////		delay_1us(1);
////	} 
//// 	SCK_HX711_H;//HX711_SCK=1; 
////  count=count^0x800000;//第25个脉冲下降沿来时，转换数据
////	delay_1us(1);
////	SCK_HX711_L;//HX711_SCK=0;  
////	return(count);
//}



void Get_Maopi(void)
{
//	Weight_Maopi = HX711_Read();	
} 

//****************************************************
//称重
//****************************************************
//void Get_Weight(void)
//{
//	HX711_Buffer = HX711_Read();
//	if(HX711_Buffer <= Weight_Maopi)			
//	{
//		Weight_Shiwu = HX711_Buffer;
//		Weight_Shiwu = Weight_Maopi-Weight_Shiwu;				      //获取实物的AD采样数值。	
//		Weight_Shiwu = (int32)((float)Weight_Shiwu/GapValue); 	//计算实物的实际重量
//		//因为不同的传感器特性曲线不一样，因此，每一个传感器需要矫正这里的GapValue这个除数。
//		//当发现测试出来的重量偏大时，增加该数值。
//		//如果测试出来的重量偏小时，减小改数值。
//	}
//}


