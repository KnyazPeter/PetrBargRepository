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

#define RESET_ENABLE_CMD (0x66)
#define MEMORY_RESET_CMD (0x99)
#define READ_STATUS_REGISTER (0x05)
#define DEFAULT_TIMEOUT 5000
#define ENTER_4_BYTE_ADDRESS_MODE 0xB7
#define EXIT_4_BYTE_ADDRESS_MODE 0xE9
#define READ_VOLATILE_CONFIGURATION_REGISTER 0x85



MT25TL01G_Error_t Wait_Ready(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
void QSPI_Init(QSPI_HandleTypeDef *qspi);
MT25TL01G_Error_t EXIT_ENTER_4_BYTE_ADDRESS_MODE(QSPI_HandleTypeDef *qspi, uint32_t cmd);
