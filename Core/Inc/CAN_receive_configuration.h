void CAN_Initialize(void);
void CAN_Filter_Mask_Config(CAN_HandleTypeDef *hcan);
uint8_t CAN_Send_Data(CAN_HandleTypeDef *hcan, uint8_t *Data, uint16_t Length,uint16_t ID);
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);
void LED_Control(uint8_t *data);

extern volatile CAN_RxHeaderTypeDef rx;  //接收结构体
extern volatile uint8_t data_mid[8];     //接收数据缓存