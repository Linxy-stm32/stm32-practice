#include "drv_bsp.h"

void BSP_Init(uint32_t Status)
{
  BSP_DC24_LU((Status & BSP_DC24_LU_ON) ? BSP_DC24_Status_ENABLED : BSP_DC24_Status_DISABLED);
  BSP_DC24_LD((Status & BSP_DC24_LD_ON) ? BSP_DC24_Status_ENABLED : BSP_DC24_Status_DISABLED);
  BSP_DC24_RU((Status & BSP_DC24_RU_ON) ? BSP_DC24_Status_ENABLED : BSP_DC24_Status_DISABLED);
  BSP_DC24_RD((Status & BSP_DC24_RD_ON) ? BSP_DC24_Status_ENABLED : BSP_DC24_Status_DISABLED);

  BSP_LED_R((Status & BSP_LED_R_ON) ? BSP_LED_Status_ENABLED : BSP_LED_Status_DISABLED);
  BSP_LED_G((Status & BSP_LED_G_ON) ? BSP_LED_Status_ENABLED : BSP_LED_Status_DISABLED);

  BSP_LED_1((Status & BSP_LED_1_ON) ? BSP_LED_Status_ENABLED : BSP_LED_Status_DISABLED);
  BSP_LED_2((Status & BSP_LED_2_ON) ? BSP_LED_Status_ENABLED : BSP_LED_Status_DISABLED);
  BSP_LED_3((Status & BSP_LED_3_ON) ? BSP_LED_Status_ENABLED : BSP_LED_Status_DISABLED);
  BSP_LED_4((Status & BSP_LED_4_ON) ? BSP_LED_Status_ENABLED : BSP_LED_Status_DISABLED);
  BSP_LED_5((Status & BSP_LED_5_ON) ? BSP_LED_Status_ENABLED : BSP_LED_Status_DISABLED);
  BSP_LED_6((Status & BSP_LED_6_ON) ? BSP_LED_Status_ENABLED : BSP_LED_Status_DISABLED);
  BSP_LED_7((Status & BSP_LED_7_ON) ? BSP_LED_Status_ENABLED : BSP_LED_Status_DISABLED);
  BSP_LED_8((Status & BSP_LED_8_ON) ? BSP_LED_Status_ENABLED : BSP_LED_Status_DISABLED);
}

void BSP_DC24_LU(Enum_BSP_DC24_Status Status)
{
  HAL_GPIO_WritePin(GPIOH, GPIO_PIN_5, (GPIO_PinState)Status);
}

void BSP_DC24_LD(Enum_BSP_DC24_Status Status)
{
  HAL_GPIO_WritePin(GPIOH, GPIO_PIN_4, (GPIO_PinState)Status);
}

void BSP_DC24_RU(Enum_BSP_DC24_Status Status)
{
  HAL_GPIO_WritePin(GPIOH, GPIO_PIN_3, (GPIO_PinState)Status);
}

void BSP_DC24_RD(Enum_BSP_DC24_Status Status)
{
  HAL_GPIO_WritePin(GPIOH, GPIO_PIN_2, (GPIO_PinState)Status);
}

void BSP_LED_R(Enum_BSP_LED_Status Status)
{
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_11, (GPIO_PinState)Status);
}

void BSP_LED_G(Enum_BSP_LED_Status Status)
{
  HAL_GPIO_WritePin(GPIOF, GPIO_PIN_14, (GPIO_PinState)Status);
}

void BSP_LED_1(Enum_BSP_LED_Status Status)
{
  HAL_GPIO_WritePin(GPIOG, GPIO_PIN_1, (GPIO_PinState)Status);
}

void BSP_LED_2(Enum_BSP_LED_Status Status)
{
  HAL_GPIO_WritePin(GPIOG, GPIO_PIN_2, (GPIO_PinState)Status);
}

void BSP_LED_3(Enum_BSP_LED_Status Status)
{
  HAL_GPIO_WritePin(GPIOG, GPIO_PIN_3, (GPIO_PinState)Status);
}

void BSP_LED_4(Enum_BSP_LED_Status Status)
{
  HAL_GPIO_WritePin(GPIOG, GPIO_PIN_4, (GPIO_PinState)Status);
}

void BSP_LED_5(Enum_BSP_LED_Status Status)
{
  HAL_GPIO_WritePin(GPIOG, GPIO_PIN_5, (GPIO_PinState)Status);
}

void BSP_LED_6(Enum_BSP_LED_Status Status)
{
  HAL_GPIO_WritePin(GPIOG, GPIO_PIN_6, (GPIO_PinState)Status);
}

void BSP_LED_7(Enum_BSP_LED_Status Status)
{
  HAL_GPIO_WritePin(GPIOG, GPIO_PIN_7, (GPIO_PinState)Status);
}

void BSP_LED_8(Enum_BSP_LED_Status Status)
{
  HAL_GPIO_WritePin(GPIOG, GPIO_PIN_8, (GPIO_PinState)Status);
}
