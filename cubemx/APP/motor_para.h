/*****************************************************************/
#ifndef		__MOTOR_PARA_H
#define		__MOTOR_PARA_H
/*****************************************************************/
#include	"MathUtils.h"
/*****************************************************************/
// HARDWARE
#define		C_ADC_REF					(3.3f)		//VDDA
#define		C_ADC_FULL					(4096.0f)	//12bits
#define		C_SHUNT_R					(0.10f)		//采样电阻
#define		C_OPAMP_GAIN				(4.9092f)	// 运放增益
#define		C_VDIV_R1					(20000.0f)	// 母线上电阻
#define		C_VDIV_R2					(1000.0f)	// 母线下电阻
/*****************************************************************/
// PU
#define		C_I_BASE					(3.0f)
#define		C_V_BASE					(12.0f)
#define		C_Z_BASE					(C_V_BASE/C_I_BASE)
//PU formula
#define		C_Q_CurrentADC2PU			Float2Q(((C_ADC_REF/C_ADC_FULL) / (C_OPAMP_GAIN*C_SHUNT_R))/C_I_BASE)
#define		C_Q_VBUS2PU					Float2Q((((C_ADC_REF/C_ADC_FULL) * (C_VDIV_R1+C_VDIV_R2)/C_VDIV_R2))/C_V_BASE)
/*****************************************************************/
// SYSTEM
#define		C_FOC_Freq					(10000.0f)
#define		C_FOC_Ts					((1.0f)/C_FOC_Freq)
/*****************************************************************/
//motor para
#define		C_MotorRs					(1.0f)
#define		C_MotorLs					(0.001f)

/*****************************************************************/
#define		C_Q_MotorSpeedMax			Float2Q(2.0f)
/*****************************************************************/
// SMO
#define		C_Q_OneQ					Float2Q(1.0f)
#define		C_Q_SMO_F					Float2Q(1.0f - C_MotorRs/(C_FOC_Freq * C_MotorLs))
#define		C_Q_SMO_G					Float2Q(1.0f / (C_MotorLs * C_FOC_Freq))
#define		C_Q_SMO_Kslide				Float2Q(10.0f)
#define     C_Q_SMO_Phi                 Float2Q(0.05f)
/* a = 2pi*Fc*C_FOC_Ts(100us); 实际截止 = a*fs_step/2pi
   10kHz 步长 → ~258Hz; 1kHz 步长(测试) → ~30Hz */
#define		C_SMO_LPF_Fc_Hz				(300.0f)
#define		C_Q_SMO_K_LPF				Float2Q(C_2PI*C_SMO_LPF_Fc_Hz*C_FOC_Ts)
/*****************************************************************/
// PLL
#define     C_Q_PLL_Kp                  Float2Q(0.01f)
#define     C_Q_PLL_Ki                  Float2Q(0.001f)
#define     C_Q_PLL_SPD_LPF             Float2Q(0.05f)
/*****************************************************************/
/*****************************************************************/
#endif
/*****************************************************************/

