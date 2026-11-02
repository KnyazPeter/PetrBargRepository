#include "flash_qspi.h"

MT25TL01G_Error_t Reset_Enable_Memory_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint32_t cmd)
{
	QSPI_CommandTypeDef command_send; /* Инициализия структуры отправки команд */
	command_send.InstructionMode  = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = cmd;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_NONE;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	/* Отправка команды */

	if ((HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK) )
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды

	}
	return NO_ERROR;
}


MT25TL01G_Error_t Wait_Ready(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
	QSPI_CommandTypeDef command_send; /* Инициализия структуры отправки команд */
	command_send.InstructionMode  = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = READ_STATUS_REGISTER;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE ;
	command_send.DummyCycles = 2;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	QSPI_AutoPollingTypeDef polling_check; // инициализация структуры авто поллинга
	polling_check.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE;
	polling_check.Interval = 0x10;
	polling_check.Mask = 0x0101;
	polling_check.Match = 0x00;
	polling_check.MatchMode = QSPI_MATCH_MODE_AND;
	polling_check.StatusBytesSize = 0x02;


if (HAL_QSPI_AutoPolling(qspi, &command_send, &polling_check, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_AUTOPOLLING;
	}
	return NO_ERROR;
}

MT25TL01G_Error_t QSPI_MT25QL512ABB_Init(QSPI_HandleTypeDef *qspi)
{
	  QSPI_Init_Check init;
	  uint16_t rec = 0;
	  if ((init.Reset_Enable_4 = Reset_Enable_Memory_cmd(qspi, MT25TL01G_QPI_MODE, RESET_ENABLE_CMD))!=0) return init.Reset_Enable_4;
	  else if ((init.Memory_Reset_4 = Reset_Enable_Memory_cmd(qspi, MT25TL01G_QPI_MODE, MEMORY_RESET_CMD))!=0) return init.Memory_Reset_4;
	  else if ((init.Wait_Ready_4 = Wait_Ready(qspi, MT25TL01G_QPI_MODE))!=0) return init.Wait_Ready_4;
	  else if ((init.Reset_Enable_1 = Reset_Enable_Memory_cmd(qspi, MT25TL01G_SPI_MODE, RESET_ENABLE_CMD))!=0) return init.Reset_Enable_1;
	  else if ((init.Memory_Reset_1 = Reset_Enable_Memory_cmd(qspi, MT25TL01G_SPI_MODE, MEMORY_RESET_CMD))!=0) return init.Memory_Reset_1;
	  else if ((init.Wait_Ready_1 = Wait_Ready(qspi, MT25TL01G_SPI_MODE))!=0) return init.Wait_Ready_1;
	  else if ((init.Enter_4_byte = EXIT_ENTER_4_BYTE_ADDRESS_MODE(qspi, MT25TL01G_SPI_MODE, ENTER_4_BYTE_ADDRESS_MODE))!=0) return init.Enter_4_byte;
	  else if ((init.Read_Vol_Conf = READ_VOL_CONFIG(qspi, MT25TL01G_SPI_MODE))!=0) return init.Read_Vol_Conf;
	  else if ((init.Write_Enable = Write_Enable(qspi, MT25TL01G_SPI_MODE))!=0) return init.Write_Enable;
	  else if ((init.Write_Config = WRITE_VOL_CONFIG(qspi, MT25TL01G_SPI_MODE, 0x3B3B))!=0) return init.Write_Config;
	  else if ((init.Wait_Ready_Config = Wait_Ready(qspi, MT25TL01G_SPI_MODE))!=0) return init.Wait_Ready_Config;
	  else if ((init.Check_Config = CHECK_VOL_CONFIG(qspi, MT25TL01G_SPI_MODE, &rec))!=0) return init.Check_Config;
	  else if ((init.Enter_Quad = Reset_Enable_Memory_cmd(qspi, MT25TL01G_SPI_MODE, ENTER_QUAD_INPUT_OUTPUT_MODE))!=0) return init.Enter_Quad;
	  else if ((init.Check_Quad = CHECK_VOL_CONFIG(qspi, MT25TL01G_QPI_MODE, &rec))!=0) return init.Check_Quad;
	  else return NO_ERROR;

}

MT25TL01G_Error_t EXIT_ENTER_4_BYTE_ADDRESS_MODE(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint32_t cmd)
{
	if ((cmd != ENTER_4_BYTE_ADDRESS_MODE) & (cmd != EXIT_4_BYTE_ADDRESS_MODE))
	{
		return WRONG_CMD;
	}
	QSPI_CommandTypeDef command_send; /* Инициализия структуры отправки команд */
	command_send.InstructionMode  = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = cmd;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_NONE;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	/* Отправка команды */

	if ((HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK) )
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды

	}
	return NO_ERROR;
}

MT25TL01G_Error_t READ_VOL_CONFIG(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
	QSPI_CommandTypeDef command_send; /* Инициализия структуры отправки команд */
	command_send.InstructionMode  = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = READ_VOLATILE_CONFIGURATION_REGISTER;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_1_LINE;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
	command_send.NbData = 2;

	uint16_t Data;
	if ((HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) == HAL_OK) )
	{
		HAL_QSPI_Receive(qspi, &Data, DEFAULT_TIMEOUT);
		if (Data == 0xFBFB)
		{
			return NO_ERROR;
		}
		else return ERROR_RECEIVE;

	}
	else return ERROR_CMD;

}
MT25TL01G_Error_t CHECK_VOL_CONFIG(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint16_t *Data)
{
	QSPI_CommandTypeDef command_send; /* Инициализия структуры отправки команд */
	command_send.InstructionMode  = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = READ_VOLATILE_CONFIGURATION_REGISTER;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
	command_send.NbData = 2;

	if ((HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) == HAL_OK) )
	{
		HAL_QSPI_Receive(qspi, Data, DEFAULT_TIMEOUT);
		if (*Data == 0x3B3B)
		{
			return NO_ERROR;
		}
		else return ERROR_RECEIVE;

	}
	else return ERROR_CMD;

}

MT25TL01G_Error_t Write_Enable(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
	QSPI_CommandTypeDef command_send; /* Инициализия структуры отправки команд */
	command_send.InstructionMode  = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = WRITE_ENABLE;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_NONE;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
	command_send.NbData = 2;

	if ((HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK) )
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды

	}

	command_send.Instruction = READ_STATUS_REGISTER;
	command_send.DataMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
	QSPI_AutoPollingTypeDef polling_check; // инициализация структуры авто поллинга
	polling_check.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE;
	polling_check.Interval = 0x10;
	polling_check.Mask = 0x0202;
	polling_check.Match = 0x0202;
	polling_check.MatchMode = QSPI_MATCH_MODE_AND;
	polling_check.StatusBytesSize = 0x02;


if (HAL_QSPI_AutoPolling(qspi, &command_send, &polling_check, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_AUTOPOLLING;
	}
	return NO_ERROR;
}

MT25TL01G_Error_t WRITE_VOL_CONFIG(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint16_t Data)
{
	QSPI_CommandTypeDef command_send; /* Инициализия структуры отправки команд */
	command_send.InstructionMode  = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = WRITE_VOLATILE_CONFIGURATION_REGISTER;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_1_LINE;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
	command_send.NbData = 2;

	if ((HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) == HAL_OK) )
	{
		if (HAL_QSPI_Transmit(qspi, &Data, DEFAULT_TIMEOUT)==HAL_OK) return NO_ERROR; //
		else return ERROR_TRANSMIT;

	}
	else return ERROR_CMD;

}


MT25TL01G_Error_t QSPI_FastRead(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout)
{
	QSPI_CommandTypeDef command_send; /* Инициализия структуры отправки команд */
	command_send.InstructionMode  = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = DTR_QUAD_INPUT_OUTPUT_FAST_READ;
	command_send.Address = Address;
	command_send.AddressMode = QSPI_ADDRESS_4_LINES;
	command_send.AddressSize = QSPI_ADDRESS_32_BITS; //  макс адрес 4х байтный
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_4_LINES;
	command_send.DummyCycles = 3;
	command_send.DdrMode = QSPI_DDR_MODE_ENABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
	command_send.NbData = data_size;

	if ((HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) == HAL_OK) )
	{
		if (HAL_QSPI_Receive(qspi, data_p, Timeout)==HAL_OK) return NO_ERROR; //
		else return ERROR_TRANSMIT;
	}
	else return ERROR_CMD;
}




MT25TL01G_Error_t QSPI_WritePage(QSPI_HandleTypeDef *qspi, uint32_t Address,  MT25TL01G_Mode_t Mode, uint8_t* data_p, uint32_t data_size, uint32_t Timeout)
{
	QSPI_Init_Check init;

		if ((init.Write_Enable = Write_Enable(qspi, MT25TL01G_QPI_MODE))!=0) return init.Write_Enable;

		QSPI_CommandTypeDef command_send; /* Инициализия структуры отправки команд */
		command_send.InstructionMode  = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
		command_send.Instruction = FOUR_BYTE_QUAD_INPUT_FAST_PROGRAM;
		command_send.Address = Address;
		command_send.AddressMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_ADDRESS_4_LINES : QSPI_ADDRESS_1_LINE;
		command_send.AddressSize = QSPI_ADDRESS_32_BITS; //  макс адрес 4х байтный
		command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
		command_send.DataMode = QSPI_DATA_4_LINES;
		command_send.DummyCycles = 0;
		command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
		command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
		command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
		command_send.NbData = data_size;

		if ((HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) == HAL_OK) )
		{
			if (HAL_QSPI_Transmit(qspi, data_p, Timeout)==HAL_OK) return Wait_Ready(qspi, Mode);
			else return ERROR_TRANSMIT;

		}
		else return ERROR_CMD;



}

MT25TL01G_Error_t QSPI_WritePages(QSPI_HandleTypeDef *qspi, uint32_t Address,  MT25TL01G_Mode_t Mode, uint8_t* data_p, uint32_t data_size, uint32_t Timeout)
{
	uint32_t counter = data_size/512;
	uint32_t ostatok = data_size%512;
	uint32_t cnt = 0;
	if (ostatok == 0)
		{
			cnt = counter;
		}
	else cnt = counter+1;
	for (uint32_t i = 0; i<cnt; i++)
	{
		if (QSPI_WritePage(qspi, Address + i*512, Mode, data_p+i*512, 512, Timeout) != NO_ERROR) return ERROR_CMD;
	}

	return NO_ERROR;
}

MT25TL01G_Error_t Sector_Erase(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode ,uint32_t Address, MT25TL01G_Erase_t Size)
{
	QSPI_Init_Check init;
	if ((init.Write_Enable = Write_Enable(qspi, MT25TL01G_QPI_MODE))!=0) return init.Write_Enable;

	QSPI_CommandTypeDef command_send; /* Инициализия структуры отправки команд */
	command_send.InstructionMode  = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = Size;
	command_send.Address = Address;
	command_send.AddressMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_ADDRESS_4_LINES : QSPI_ADDRESS_1_LINE;
	command_send.AddressSize = QSPI_ADDRESS_32_BITS; //  макс адрес 4х байтный
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_NONE ;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
	command_send.NbData = 0;


	if ((HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) == HAL_OK) )
	{
		return Wait_Ready(qspi, MT25TL01G_QPI_MODE);
	}
	else return ERROR_CMD;

}
MT25TL01G_Error_t Full_Erase(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)

{
	QSPI_Init_Check init;
	if ((init.Write_Enable = Write_Enable(qspi, MT25TL01G_QPI_MODE))!=0) return init.Write_Enable;

	QSPI_CommandTypeDef command_send; /* Инициализия структуры отправки команд */
	command_send.InstructionMode  = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = BULK_ERASE;
	command_send.Address = 0;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AddressSize = 0;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_NONE ;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
	command_send.NbData = 0;


	if ((HAL_QSPI_Command(qspi, &command_send, 10000) == HAL_OK) )
	{
		return Wait_Ready(qspi, MT25TL01G_QPI_MODE);
	}
	else return ERROR_CMD;

}
