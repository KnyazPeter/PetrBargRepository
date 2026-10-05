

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
ERROR_AUTOPOLLING
}MT25TL01G_Error_t; //тип данных для классификации кодов ошибки \

#define RESET_ENABLE_CMD (0x66)
#define MEMORY_RESET_CMD (0x99)
#define READ_STATUS_REGISTER (0x05)
#define DEFAULT_TIMEOUT 5000

MT25TL01G_Error_t Reset_Enable_Memory_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint32_t cmd);


