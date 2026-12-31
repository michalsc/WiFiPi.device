/*
    Copyright © 2021 Michal Schulz <michal.schulz@gmx.de>
    https://github.com/michalsc

    This Source Code Form is subject to the terms of the
    Mozilla Public License, v. 2.0. If a copy of the MPL was not distributed
    with this file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/


#include <exec/types.h>
#include <exec/execbase.h>
#include <exec/io.h>
#include <exec/errors.h>

#if defined(__INTELLISENSE__)
#include <clib/exec_protos.h>
#include <clib/mailbox_protos.h>
#else
#include <proto/exec.h>
#include <proto/mailbox.h>
#endif

#include <libraries/configregs.h>
#include <libraries/configvars.h>

#include <stdint.h>

#include "wifipi.h"

uint32_t get_clock_rate(uint32_t clock_id, struct WiFiBase * WiFiBase)
{
    APTR MailboxBase = WiFiBase->w_MailBoxBase;

    return MB_GetClockRate(clock_id);
}

uint32_t set_clock_rate(uint32_t clock_id, uint32_t speed, struct WiFiBase * WiFiBase)
{
    APTR MailboxBase = WiFiBase->w_MailBoxBase;

    return MB_SetClockRate(clock_id, speed);
}

uint32_t get_clock_state(uint32_t id, struct WiFiBase * WiFiBase)
{
    APTR MailboxBase = WiFiBase->w_MailBoxBase;

    return MB_GetClockState(id);
}

uint32_t set_clock_state(uint32_t id, uint32_t state, struct WiFiBase * WiFiBase)
{
    APTR MailboxBase = WiFiBase->w_MailBoxBase;

    return MB_SetClockState(id, state);
}

uint32_t get_power_state(uint32_t id, struct WiFiBase * WiFiBase)
{
    APTR MailboxBase = WiFiBase->w_MailBoxBase;

    return MB_GetPowerState(id);
}

uint32_t set_power_state(uint32_t id, uint32_t state, struct WiFiBase * WiFiBase)
{
    APTR MailboxBase = WiFiBase->w_MailBoxBase;

    return MB_SetPowerState(id, state);
}

uint32_t get_extgpio_state(uint32_t id, struct WiFiBase * WiFiBase)
{
    APTR MailboxBase = WiFiBase->w_MailBoxBase;
    ULONG FBReq[16];

    FBReq[0] = 4*8;         // Length
    FBReq[1] = 0;           // Request
    FBReq[2] = 0x00030041;  // GET_GPIO_STATE
    FBReq[3] = 8;
    FBReq[4] = 0;
    FBReq[5] = 128 + id;
    FBReq[6] = 0;
    FBReq[7] = 0;

    MB_RawCommand(FBReq);

    return FBReq[6];
}

uint32_t set_extgpio_state(uint32_t id, uint32_t state, struct WiFiBase * WiFiBase)
{
    APTR MailboxBase = WiFiBase->w_MailBoxBase;
    ULONG FBReq[16];

    FBReq[0] = 4*8;         // Length
    FBReq[1] = 0;           // Request
    FBReq[2] = 0x00038041;  // SET_GPIO_STATE
    FBReq[3] = 8;
    FBReq[4] = 0;
    FBReq[5] = 128 + id;
    FBReq[6] = state;
    FBReq[7] = 0;

    MB_RawCommand(FBReq);

    return FBReq[6];
}
