#include "temperatureSensor.h"

void Temperture_IO_Init()
{
	//外部INTERNAL   	DATA:PB8  POWER:PB9(拉高)
	gpio_init(INTERNAL_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ,INTERNAL_POWER_PIN);
	gpio_bit_set(INTERNAL_PORT,INTERNAL_POWER_PIN);
	gpio_init(INTERNAL_PORT, GPIO_MODE_OUT_OD, GPIO_OSPEED_50MHZ,INTERNAL_DATA_PIN);
	gpio_bit_set(INTERNAL_PORT,INTERNAL_DATA_PIN);
	
	//外部  EXTERNAL   DATA:PE0  POWER:PE1(拉高)
	gpio_init(EXTERNAL_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ,EXTERNAL_POWER_PIN);
	gpio_bit_set(EXTERNAL_PORT,EXTERNAL_POWER_PIN);
	gpio_init(EXTERNAL_PORT, GPIO_MODE_OUT_OD, GPIO_OSPEED_50MHZ,EXTERNAL_DATA_PIN);
	gpio_bit_set(EXTERNAL_PORT,EXTERNAL_DATA_PIN);
	
	//模拟I2C	  内部温度传感器I2C2  SCL:PA8    SDA:PC9
	gpio_init(I2C_SOFT_SCL_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, I2C_SOFT_SCL_PIN);
	gpio_init(I2C_SOFT_SDA_PORT, GPIO_MODE_OUT_OD, GPIO_OSPEED_50MHZ, I2C_SOFT_SDA_PIN);
	
	gpio_bit_set(I2C_SOFT_SCL_PORT, I2C_SOFT_SCL_PIN);
	gpio_bit_set(I2C_SOFT_SDA_PORT, I2C_SOFT_SDA_PIN);
}

void init_internal_ds80()
{
	Internal_Output_High;
	RequestData(2);
	Internal_Output_LOW;
	RequestData(750);
	Internal_Output_High;
	RequestData(400);
}

void write_internal_ds80(uint8_t byte_to_send)
{
	uint8_t i=0;
	for(i=0;i<8;i++)
	{
		Internal_Output_LOW;
		RequestData(2);     //主机拉低总线写数据时间2us
		if(byte_to_send & 0x01)				//如果写入1，必须在15us之内把总线拉高 为0 保持60us即可
		{
			Internal_Output_High;
		}
		else
		{
			Internal_Output_LOW;	
		}
		RequestData(60);    //确保从机以及成功读取到该位数据
		Internal_Output_High;  //一位发送完成 释放总线
		byte_to_send >>=1;//标志位移位
		RequestData(2);     //位间隙2us
	}
}

/*读*/
uint8_t internal_ReadByte(void)
{
	uint8_t i,data=0;
	for(i=0;i<8;i++)
	{
		Internal_Output_LOW;  
		RequestData(2);  
		Internal_Output_High; 
		RequestData(10); 
		data >>=1 ; 
		if(gpio_input_bit_get(INTERNAL_PORT,INTERNAL_DATA_PIN)) 
		{
			data |=0x80;
		}
		RequestData(60); 
		Internal_Output_High;  
	}
	return data;
}

void init_external_ds80()
{
	EXTERNAL_Output_High;
	RequestData(2);
	EXTERNAL_Output_LOW;
	RequestData(750);
	EXTERNAL_Output_High;
	RequestData(400);
}

void write_external_ds80(uint8_t byte_to_send)
{
	uint8_t i=0;
	for(i=0;i<8;i++)
	{
		EXTERNAL_Output_LOW;
		RequestData(2);     //主机拉低总线写数据时间2us
		if(byte_to_send & 0x01)				//如果写入1，必须在15us之内把总线拉高 为0 保持60us即可
		{
			EXTERNAL_Output_High;
		}
		else
		{
			EXTERNAL_Output_LOW;	
		}
		RequestData(60);    //确保从机以及成功读取到该位数据
		EXTERNAL_Output_High;  //一位发送完成 释放总线
		byte_to_send >>=1;//标志位移位
		RequestData(2);     //位间隙2us
	}
}

/*读*/
uint8_t external_ReadByte(void)
{
	uint8_t i,data=0;
	for(i=0;i<8;i++)
	{
		EXTERNAL_Output_LOW;  
		RequestData(2);  
		EXTERNAL_Output_High; 
		RequestData(10); 
		data >>=1 ; 
		if(gpio_input_bit_get(EXTERNAL_PORT,EXTERNAL_DATA_PIN)) 
		{
			data |=0x80;
		}
		RequestData(60); 
		EXTERNAL_Output_High;  
	}
	return data;
}

void temperture_i2c_w_SDA(uint8_t bit_value)
{
	gpio_bit_write(I2C_SOFT_SDA_PORT, I2C_SOFT_SDA_PIN, (bit_status)bit_value);
	RequestData(10);
}

void temperture_i2c_w_SCL(uint8_t bit_value)
{
	gpio_bit_write(I2C_SOFT_SCL_PORT, I2C_SOFT_SCL_PIN, (bit_status)bit_value);
	RequestData(10);
}

uint8_t temperture_i2c_r_SDA(void){
	return gpio_input_bit_get(I2C_SOFT_SDA_PORT, I2C_SOFT_SDA_PIN);
}

void temperture_i2c_start(void)		//i2c的起始
{
	//SDA高，SCL高，SDA低，SCL低;   
	temperture_i2c_w_SDA(1);
	temperture_i2c_w_SCL(1);
	temperture_i2c_w_SDA(0);
	temperture_i2c_w_SCL(0);
}

void temperture_i2c_stop(void)			//i2c的结束
{
	temperture_i2c_w_SDA(0);
	temperture_i2c_w_SCL(1);
	temperture_i2c_w_SDA(1);
}

void temperture_i2c_send_byte(uint8_t data)		//SDA发送一个byte
{
	uint8_t i;
	for(i = 0; i < 8; i++){
		temperture_i2c_w_SDA(data & (0x80>>i));
		temperture_i2c_w_SCL(1);
		temperture_i2c_w_SCL(0);
	}
}

uint8_t temperture_i2c_read_byte(void)		//SDA读一个byte
{
	uint8_t i;
	uint8_t result = 0x00;
	temperture_i2c_w_SDA(1);
	for(i = 0; i < 8; i++){
		temperture_i2c_w_SCL(1);
		if(temperture_i2c_r_SDA())
			result = result | (0x80>>i);//读SDA的bit值
		temperture_i2c_w_SCL(0);
	}	
	return result;
}

void temperture_i2c_ack(void)		//主机应答
{
	temperture_i2c_w_SCL(0);
	temperture_i2c_w_SDA(0);
	temperture_i2c_w_SCL(1);
	temperture_i2c_w_SCL(0);
}

void temperture_i2c_nack(void)		//主机非应答
{
	temperture_i2c_w_SCL(0);
	temperture_i2c_w_SDA(1);
	temperture_i2c_w_SCL(1);
	temperture_i2c_w_SCL(0);
}

uint8_t temperture_i2c_read_ack(void)		//主机读应答
{
	uint8_t ack_result;
	temperture_i2c_w_SDA(1);
	temperture_i2c_w_SCL(1);
	ack_result = temperture_i2c_r_SDA();
	temperture_i2c_w_SCL(0);
	return ack_result;	
}

float mci_temperture_read(void)
{
	uint16_t temp,temp_H,temp_L;
	float result;
	temperture_i2c_start();
	temperture_i2c_send_byte(0x90);
	temperture_i2c_read_ack();
	temperture_i2c_send_byte(0x00);
	temperture_i2c_read_ack();
	temperture_i2c_stop();
	RequestData(26);
	temperture_i2c_start();
	temperture_i2c_send_byte(0x91);
	temperture_i2c_read_ack();
	temp_H=temperture_i2c_read_byte();
	temperture_i2c_ack();
	temp_L=temperture_i2c_read_byte();
	temperture_i2c_ack();
	temperture_i2c_stop();
	temp=temp_H;
	temp=((temp<<8)+temp_L)>>4;
	result=temp*0.0625;
	return result;
}


void GetTempertureData()
{
	uint8_t temp_H,temp_L;
	
	init_internal_ds80();   
	write_internal_ds80(0xCC); 
	write_internal_ds80(0x44);
	
	init_internal_ds80();   
	write_internal_ds80(0xCC); 
	write_internal_ds80(0xBE); 
		
	temp_L=internal_ReadByte(); 
	temp_H=internal_ReadByte(); 
	SensorData[3][1] = temp_L|(temp_H<<8);  

	if(SensorData[3][1] > 0)
	{
		SSensorData[3] = SensorData[3][1]*0.0625;
	}
	else
	{
		SSensorData[3] = (~SensorData[3][1]+1)*0.0625;
	}	
	SensorData[3][1] = (int16_t)(SSensorData[3]*100);
#ifdef DEBUG_TEMPERTURE	
	printf("Internal temperture:%.2f  %d\r\n",SSensorData[3],SensorData[3][1]);
#endif
	
	init_external_ds80();   
	write_external_ds80(0xCC); 
	write_external_ds80(0x44);
	
	init_external_ds80();   
	write_external_ds80(0xCC); 
	write_external_ds80(0xBE); 
		
	temp_L=external_ReadByte(); 
	temp_H=external_ReadByte(); 
	SensorData[4][1] = temp_L|(temp_H<<8);  

	if(SensorData[4][1] > 0)
	{
		SSensorData[4] = SensorData[4][1]*0.0625;
	}
	else
	{
		SSensorData[4] = (~SensorData[4][1]+1)*0.0625;
	}	
	SensorData[4][1] = (int16_t)(SSensorData[4]*100);
#ifdef DEBUG_TEMPERTURE	
	printf("External temperture:%.2f  %d\r\n",SSensorData[4],SensorData[4][1]);
#endif
	
	fwdgt_counter_reload();
	SSensorData[5] = mci_temperture_read();
	SensorData[5][1] = (int16_t)(SSensorData[5]*100);
#ifdef DEBUG_TEMPERTURE	
	printf("MCI temperture:%.2f  %d\r\n",SSensorData[5],SensorData[5][1]);
#endif
}

