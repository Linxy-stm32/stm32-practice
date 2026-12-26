#include "drv_can.h"

Struct_CAN_Manage_Object CAN1_Manage_Object = {0};
Struct_CAN_Manage_Object CAN2_Manage_Object = {0};

uint8_t CAN1_0x1ff_Tx_Data[8];
uint8_t CAN1_0x200_Tx_Data[8];
uint8_t CAN1_0x2ff_Tx_Data[8];

uint8_t CAN2_0x1ff_Tx_Data[8];
uint8_t CAN2_0x200_Tx_Data[8];
uint8_t CAN2_0x2ff_Tx_Data[8];

uint8_t CAN1_0x220_Tx_Data[8];

void CAN_Init(CAN_HandleTypeDef *hcan, CAN_Call_Back Callback_Function)
{
  CAN_Filter_Mask_Config(hcan, CAN_FILTER(0) | CAN_FIFO_0 | CAN_STDID | CAN_DATA_TYPE, 0, 0);
  CAN_Filter_Mask_Config(hcan, CAN_FILTER(1) | CAN_FIFO_1 | CAN_STDID | CAN_DATA_TYPE, 0, 0);

  if (hcan->Instance == CAN1)
  {
    CAN1_Manage_Object.CAN_Handler = hcan;
    CAN1_Manage_Object.Callback_Function = Callback_Function;
  }
  else if (hcan->Instance == CAN2)
  {
    CAN2_Manage_Object.CAN_Handler = hcan;
    CAN2_Manage_Object.Callback_Function = Callback_Function;
  }

  HAL_CAN_Start(hcan);
}

void CAN_Filter_Mask_Config(CAN_HandleTypeDef *hcan, uint8_t Object_Para, uint32_t ID, uint32_t Mask_ID)
{
  CAN_FilterTypeDef filter;

  if (Object_Para & 0x01)
  {
    return;
  }
  if ((Object_Para & 0x02) >> 1)
  {
    return;
  }

  filter.FilterIdHigh = (ID & 0x7FF) << 5;
  filter.FilterIdLow = 0x0000;
  filter.FilterMaskIdHigh = (Mask_ID & 0x7FF) << 5;
  filter.FilterMaskIdLow = 0x0000;
  filter.FilterBank = (Object_Para >> 3) & 0x1F;
  filter.FilterMode = CAN_FILTERMODE_IDMASK;
  filter.FilterScale = CAN_FILTERSCALE_32BIT;
  filter.FilterActivation = ENABLE;
  filter.SlaveStartFilterBank = 14;
  filter.FilterFIFOAssignment = (Object_Para >> 2) & 0x01;

  HAL_CAN_ConfigFilter(hcan, &filter);
}

uint8_t CAN_Send_Data(CAN_HandleTypeDef *hcan, uint16_t ID, uint8_t *Data, uint16_t Length)
{
  CAN_TxHeaderTypeDef tx_header;
  uint32_t used_mailbox;

  tx_header.StdId = ID;
  tx_header.ExtId = 0;
  tx_header.IDE = CAN_ID_STD;
  tx_header.RTR = CAN_RTR_DATA;
  tx_header.DLC = Length;
  tx_header.TransmitGlobalTime = DISABLE;

  return HAL_CAN_AddTxMessage(hcan, &tx_header, Data, &used_mailbox);
}

void TIM_CAN_PeriodElapsedCallback(void)
{
  CAN_Send_Data(&hcan1, 0x1ff, CAN1_0x1ff_Tx_Data, 8);
  CAN_Send_Data(&hcan1, 0x200, CAN1_0x200_Tx_Data, 8);
  CAN_Send_Data(&hcan1, 0x2ff, CAN1_0x2ff_Tx_Data, 8);

  CAN_Send_Data(&hcan2, 0x1ff, CAN2_0x1ff_Tx_Data, 8);
  CAN_Send_Data(&hcan2, 0x200, CAN2_0x200_Tx_Data, 8);
  CAN_Send_Data(&hcan2, 0x2ff, CAN2_0x2ff_Tx_Data, 8);
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
  static Struct_CAN_Rx_Buffer rx_buffer;

  if (hcan->Instance == CAN1)
  {
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_buffer.Header, rx_buffer.Data);
    if (CAN1_Manage_Object.Callback_Function != NULL)
    {
      CAN1_Manage_Object.Callback_Function(&rx_buffer);
    }
  }
  else if (hcan->Instance == CAN2)
  {
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_buffer.Header, rx_buffer.Data);
    if (CAN2_Manage_Object.Callback_Function != NULL)
    {
      CAN2_Manage_Object.Callback_Function(&rx_buffer);
    }
  }
}

void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
  static Struct_CAN_Rx_Buffer rx_buffer;

  if (hcan->Instance == CAN1)
  {
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO1, &rx_buffer.Header, rx_buffer.Data);
    if (CAN1_Manage_Object.Callback_Function != NULL)
    {
      CAN1_Manage_Object.Callback_Function(&rx_buffer);
    }
  }
  else if (hcan->Instance == CAN2)
  {
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO1, &rx_buffer.Header, rx_buffer.Data);
    if (CAN2_Manage_Object.Callback_Function != NULL)
    {
      CAN2_Manage_Object.Callback_Function(&rx_buffer);
    }
  }
}
