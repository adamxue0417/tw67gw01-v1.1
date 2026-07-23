//#include "config.h"
//u16 filter[3][16];
//u8  AdCnt[3];
//u32 AdSum[3];
////u16 AdVal[1];
////u8  Err[1];
//int16 CTemp[3],CTempPre[3];
//u16 CSetTemp[3];
//TC_Parm TC;//,TC_TEST
//void gettemp(u8 ch)
//{
//	u16 i;
//	int16 caltemp=0;
//	u16 temp=0;
//	
//	TC.A=TCA_DEF;
//	TC.B=TCB_DEF;	
//	if(adc_value[ch]>AdValMax)     
//	{
//			AdCnt[ch]=0;AdSum[ch]=0;CTemp[ch]=ThermocoupleTempErr;				   		
//	}
//	else
//	{
//		AdSum[ch]+=adc_value[ch];
//		AdCnt[ch]++;
//		if(AdCnt[ch]>=AdCntMax)
//		{
//				AdCnt[ch]=0;
//				
//				temp=AdSum[ch];
//				AdSum[ch]=0;
//					
//				for(i=0;i<7;i++) filter[ch][i]=filter[ch][i+1];
//				
//				filter[ch][7]=temp;
//				
//				for(i=0,temp=0;i<8;i++) temp+=filter[ch][i];
//			
//				temp>>=3;
//			
//			
//				//计算温度
//				caltemp=(temp*500l/(TC.B-TC.A)-500l*TC.A/(TC.B-TC.A));
//			//	caltemp=(temp-TC.A)*500l/(TC.B-TC.A);
//				if(caltemp<TempMin) caltemp=TempMin;//最低-20℃
//				else if(caltemp>=TempMAX) caltemp=TempMAX;//最高800℃
//					
//							
//					
//			    //TempCtrlFailTest
//			    if(CTempPre[ch]<caltemp) CTempPre[ch]=caltemp;
//			    else
//			    {
//			    	if(CTempPre[ch]-caltemp>TempFailMax)
//			    	{
//			    
//	
//			    	}
//			    	
//			    }
//				CTemp[ch]=caltemp*9/5+32;//转化为华氏度
//			
//		}		
//	} 				
//}

//Thermocouple_GetTypeDef ThermocoupleTempGet_Task(void)
//{
//	    Thermocouple_GetTypeDef ThermocoupleTemp;
//      gettemp(Thermocouple1Temp_ADC);
//	    gettemp(Thermocouple2Temp_ADC);
//	    ThermocoupleTemp.Thermocouple1=CTemp[Thermocouple1Temp_ADC];
//	    ThermocoupleTemp.Thermocouple2=CTemp[Thermocouple2Temp_ADC];
//	    return ThermocoupleTemp;
//	

//}
