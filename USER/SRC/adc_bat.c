#include "adc_bat.h"
#include "string.h" 

//ADC获取电量初始化函数
//ADC_BAT----PC0       采用的通道----ADC1_IN10        ADC/GPIOC--APB2
void adc_bat_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC|RCC_APB2Periph_ADC1,ENABLE);
	
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	
		GPIO_InitTypeDef GPIO_InitStruct;
		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;
		GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &GPIO_InitStruct);
	
	// ADC 基本配置
		ADC_DeInit(ADC1);
		ADC_InitTypeDef  ADC_InitStructure;
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;  //独立模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;       //关闭扫描
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE; //连续转换
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None; //无外部触发
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right; //右对齐
    ADC_InitStructure.ADC_NbrOfChannel = 1;            
    ADC_Init(ADC1, &ADC_InitStructure);
	
	//ADC使能
    ADC_Cmd(ADC1,ENABLE);
    //ADC通道选择
    ADC_RegularChannelConfig(ADC1,ADC_Channel_10,1,ADC_SampleTime_239Cycles5);
    //复位校准
    ADC_ResetCalibration(ADC1);
    //判断初始化是否完成
    while(ADC_GetResetCalibrationStatus(ADC1));
    //进行ADC校准
    ADC_StartCalibration(ADC1);
    //判断校准是否完成
    while(ADC_GetCalibrationStatus(ADC1));
    //启动ADC转换--软件触发
    ADC_SoftwareStartConvCmd(ADC1,ENABLE);
    //等待触发完成
    while(ADC_GetSoftwareStartConvStatus(ADC1));
}

//获取转换后的值
u16 Get_BatVal(void)
{
    //判断ADC的EOC（转换结束）标志位是否置1
    while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC) == RESET);
    //返回获获取到的转换值（从规则通道）
    return ADC_GetConversionValue(ADC1);
}

//对得到的电池的电压值进行冒泡排序
void BatVal_Sort(u16 *arr,u8 num)
{
    for(u8 i=0;i<num-1;i++)
    {
        for(u8 j=0;j<num-i-1;j++)
        {
            if(arr[j]>arr[j+1])
            {
                arr[j]^=arr[j+1];
                arr[j+1]^=arr[j];
                arr[j]^=arr[j+1];
            }
        }
    }
}

//存放的是ADC采集到的原始数据
u16 primitiveVal[FILTERARR_MAXNUM]={0};

//通过滤波函数，取数组中值，然后得到准确结果
u16 FilterBatVal(void)
{
    u16 filter_val[FILTERARR_MAXNUM]={0};
    u8 i=0;
    //对数组的数据往前移动一个 腾出新的空间来存储ADC采集到的原始数据
    for(i=0;i<FILTERARR_MAXNUM-1;i++)
        primitiveVal[i]=primitiveVal[i+1];
    
    //最后一个空间空出来之后赋新值
    primitiveVal[i]=Get_BatVal();
    //然后进行数组赋值 赋值到滤波数组里面
    
    memcpy(filter_val,primitiveVal,sizeof(primitiveVal));
    //赋值完 新值之后 进行冒泡升序排序
    BatVal_Sort(filter_val,FILTERARR_MAXNUM);
    
    //然后进行中值滤波
    //如果是奇数 则直接进行取中值
    if(FILTERARR_MAXNUM%2)
        return filter_val[FILTERARR_MAXNUM/2];
    //如果是偶数 则进行中值相加除以2
    else
        return (filter_val[FILTERARR_MAXNUM/2-1]+filter_val[FILTERARR_MAXNUM/2])/2;
}

//得到电池电量的百分比--电压值
u8 GetBatPerVal(u16 bat_adc_val)
{
    u16 bat_diff = 0;
    u8 per_val = 0;

    // 边界处理：低于没电阈值，电量为0
    if(bat_adc_val <= BAT_EMPTY_VAL)
        return 0;
    // 高于满电阈值，电量为100
    else if(bat_adc_val >= BAT_FULL_VAL)
        return 100;
    // 中间值线性转换为百分比
    else
    {
        bat_diff = bat_adc_val - BAT_EMPTY_VAL;
        per_val = (bat_diff * 100) / (BAT_FULL_VAL - BAT_EMPTY_VAL);
        return per_val;
    }
}

