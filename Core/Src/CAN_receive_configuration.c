#include "main.h"
#include "can.h"
#include "gpio.h"
#include "stm32f1xx_hal_gpio.h"
#include <stdint.h>
#include <stdio.h>






//can通信初始化
void CAN_Initialize(void)
{
  HAL_CAN_Start(&hcan);
  //使能CAN接收中断
  __HAL_CAN_ENABLE_IT(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
  __HAL_CAN_ENABLE_IT(&hcan, CAN_IT_RX_FIFO1_MSG_PENDING);
}



void CAN_Filter_Mask_Config(CAN_HandleTypeDef *hcan) 
{
  CAN_FilterTypeDef can_filter_init_structure;

  can_filter_init_structure.FilterBank = 0;
  // 滤波器模式, 设置ID掩码模式
  can_filter_init_structure.FilterMode = CAN_FILTERMODE_IDMASK;
  // 32位滤波模式
  can_filter_init_structure.FilterScale = CAN_FILTERSCALE_32BIT;

  //从机ID配置//  从机的ID是0x560

  // ID的高16bit 要接受主机数据
  can_filter_init_structure.FilterIdHigh = 0x100 << 5;
  // ID的低16bit
  can_filter_init_structure.FilterIdLow = 0x0000;
  // 掩码后屏蔽位的高16bit
  can_filter_init_structure.FilterMaskIdHigh = 0x7FF << 5;
  // 掩码后屏蔽位的低16bit
  can_filter_init_structure.FilterMaskIdLow = 0x0000;
  

  // 滤波器绑定FIFOx, 只能绑定一个
  can_filter_init_structure.FilterFIFOAssignment = CAN_FILTER_FIFO0;
  //开启滤波器
  can_filter_init_structure.FilterActivation = ENABLE;

  HAL_CAN_ConfigFilter(hcan, &can_filter_init_structure);
  //(+) HAL_CAN_ConfigFilter            : Configure the CAN reception filters
  //将配置好的滤波器结构体传给HAL_CAN_ConfigFilter函数配置
}






  /*HAL_StatusTypeDef的返回值
  HAL_OK       = 0x00U,
  HAL_ERROR    = 0x01U,
  HAL_BUSY     = 0x02U,
  HAL_TIMEOUT  = 0x03U  */
  
void LED_Control(uint8_t *data)
{
  
  if (data[0] == 1) {
    // 这里不需要延时，直接点灯你sb吧这里哪里来的开关
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_1);
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_2);
    
  }/*else {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET);
  }*/
  //按一下开关就会改变灯的状态
}


//传数据
uint8_t CAN_Send_Data(CAN_HandleTypeDef *hcan,uint8_t *Data, uint16_t Length ,uint16_t ID){
    CAN_TxHeaderTypeDef tx_header = {0};
    uint32_t used_mailbox;

    tx_header.StdId = ID;
    tx_header.ExtId = 0;
    tx_header.IDE = 0;
    tx_header.RTR = 0;
    tx_header.DLC = Length;

    return (HAL_CAN_AddTxMessage(hcan, &tx_header, Data, &used_mailbox));
}


/* B 板 CAN 接收回调：收到 A 的帧后，回传 */

//中断函数
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef rx;
    uint8_t buf[8] = {0};              

    
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx, buf);

    /* ③ 用数据点灯 */
    LED_Control(buf);

    /* ④ 用同一份数据回传 */
    uint8_t number[1] = {0};
    if (rx.DLC >= 2) {
       number[0] = buf[1];
      CAN_Send_Data(hcan,number,1,0x560);
    }
}

