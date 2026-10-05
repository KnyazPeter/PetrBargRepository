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

	if ((HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK) || (cmd != RESET_ENABLE_CMD)||(cmd != MEMORY_RESET_CMD))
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
	command_send.DataMode = QSPI_DATA_4_LINES;
	command_send.DummyCycles = 0;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	QSPI_AutoPollingTypeDef polling_check; // инициализация структуры авто поллинга
	polling_check.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE;
	polling_check.Interval = 0x10;
	polling_check.Mask = 0x01;
	polling_check.Match = 0x00;
	polling_check.MatchMode = QSPI_MATCH_MODE_AND;
	polling_check.StatusBytesSize = 0x01;


	if ((HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK) || HAL_QSPI_AutoPolling(qspi, &command_send, &polling_check, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды

	}
	return NO_ERROR;
}


