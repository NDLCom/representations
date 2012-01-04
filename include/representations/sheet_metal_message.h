#ifndef _SHEETMETALMESSAGE_H_
#define _SHEETMETALMESSAGE_H_

#include "representation.h"

#define REPRESENTATIONS_SHEET_METAL_HAND_MSG_TYPE_FPGA_TO_ControlGUI 0
#define REPRESENTATIONS_SHEET_METAL_HAND_MSG_TYPE_ControlGUI_TO_FPGA 1

struct SheetMetalMessage
{
    struct Representation mBase;

    /**
     * the payload contains angles OR pwm-setpoint, depending on the value of msgType
     *
     * if ControlGUI->FPGA:
     *  package contains 8 angle-setpoints for the pwm-servos, as values from 0x0000 (0%) to 0x0706 (100%)
     *  | pwm_le_prox | pwm_le_dis | pwm_mid_prox | pwm_mid_dis | pwm_ri_prox | pwm_ri_dis | pwm_le_swi | pwm_ri_swi |
     *  note that the real hardware has limitations on how far the servo can move. these limits
     *  should be guarded by the one who is transmitting the angles. the vhdl-code does not know
     *  these!
     *
     * if FPGA->ControlGUI:
     *  since the sheetmetalhand has only 6ichaus encoder, only 6 angles are reported!
     *  package contains 6 IC-haus measurements as 12bit value, in values from 0 to 4096
     *  | ich_le_prox | ich_le_dis | ich_mid_prox | ich_mid_dis | ich_ri_prox | ich_ri_dis |
     *
     */
    uint16_t values[8];
    /**
     * when package comes from fpga, the synthesis time since the epoch is delivered
     */
    uint16_t svnRev;
    /**
     * this one is used to distinguish the data-direction of the telegramm
     *
     * if 0 then send from FPGA to ControlGUI if 1 then send from ControlGUI to FPGA
     */
    uint8_t msgType;
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct SheetMetalMessage : public ::SheetMetalMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_SHEETMETALMESSAGE_H_
