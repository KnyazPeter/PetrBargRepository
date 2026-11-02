#include <main.h>

typedef enum
{
MT25TL01G_SPI_MODE = 0,      /*команды в формате 1-1-1*/
MT25TL01G_SPI_2IO_MODE,      /*команды в формате 1-1-2, команды в формате 1-2-2 */
MT25TL01G_SPI_4IO_MODE,      /*команды в формате 1-1-4, 1-4-4*/
MT25TL01G_QPI_MODE           /* команды в формате 4-4-4 */
}MT25TL01G_Mode_t; //тип данных для выбора режимов работы интерфейса

typedef enum
{
NO_ERROR = 0,
ERROR_CMD,
ERROR_TRANSMIT,
ERROR_RECEIVE,
ERROR_AUTOPOLLING,
WRONG_CMD
}MT25TL01G_Error_t; //тип данных для классификации кодов ошибки \

typedef enum
{
	ERASE_4_KB = 0x20,
	ERASE_32_KB = 0x52,
	ERASE_SECTOR = 0xD8
}MT25TL01G_Erase_t;

typedef struct
{
	MT25TL01G_Error_t Reset_Enable_4;
	MT25TL01G_Error_t Memory_Reset_4;
	MT25TL01G_Error_t Wait_Ready_4;
	MT25TL01G_Error_t Reset_Enable_1;
	MT25TL01G_Error_t Memory_Reset_1;
	MT25TL01G_Error_t Wait_Ready_1;
	MT25TL01G_Error_t Enter_4_byte;
	MT25TL01G_Error_t Read_Vol_Conf;
	MT25TL01G_Error_t Write_Enable;
	MT25TL01G_Error_t Write_Config;
	MT25TL01G_Error_t Wait_Ready_Config;
	MT25TL01G_Error_t Check_Config;
	MT25TL01G_Error_t Enter_Quad;
	MT25TL01G_Error_t Check_Quad;

}QSPI_Init_Check;

#define RESET_ENABLE_CMD 0x66
#define MEMORY_RESET_CMD 0x99
#define READ_STATUS_REGISTER 0x05
#define DEFAULT_TIMEOUT 5000
#define ENTER_4_BYTE_ADDRESS_MODE 0xB7
#define EXIT_4_BYTE_ADDRESS_MODE 0xE9
#define READ_VOLATILE_CONFIGURATION_REGISTER 0x85
#define WRITE_ENABLE 0x06
#define WRITE_DISABLE 0x04
#define WRITE_VOLATILE_CONFIGURATION_REGISTER 0x81
#define ENTER_QUAD_INPUT_OUTPUT_MODE 0x35
#define DTR_QUAD_INPUT_OUTPUT_FAST_READ 0xED
#define FOUR_BYTE_QUAD_INPUT_FAST_PROGRAM 0x34
#define BULK_ERASE 0xC7

MT25TL01G_Error_t Wait_Ready(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
void QSPI_Init(QSPI_HandleTypeDef *qspi);
MT25TL01G_Error_t EXIT_ENTER_4_BYTE_ADDRESS_MODE(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint32_t cmd);
MT25TL01G_Error_t READ_VOL_CONFIG(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Write_Enable(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t WRITE_VOL_CONFIG(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint16_t Data);
MT25TL01G_Error_t CHECK_VOL_CONFIG(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint16_t *Data);
MT25TL01G_Error_t QSPI_FastRead(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout);
MT25TL01G_Error_t QSPI_WritePage(QSPI_HandleTypeDef *hqspi, uint32_t Address,  MT25TL01G_Mode_t Mode, uint8_t* data_p, uint32_t data_size, uint32_t Timeout);
MT25TL01G_Error_t QSPI_WritePages(QSPI_HandleTypeDef *hqspi, uint32_t Address,  MT25TL01G_Mode_t Mode, uint8_t* data_p, uint32_t data_size, uint32_t Timeout);
MT25TL01G_Error_t Sector_Erase(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode ,uint32_t Address, MT25TL01G_Erase_t Size);
MT25TL01G_Error_t Full_Erase(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
