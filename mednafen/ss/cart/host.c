/******************************************************************************/
/* Mednafen Sega Saturn Emulation Module                                      */
/******************************************************************************/
/* host.c - Cartridge emulated by the frontend
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 2
** of the License, or (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program; if not, write to the Free Software Foundation, Inc.,
** 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
*/

#include <stdint.h>
#include <stddef.h>
#include <boolean.h>

#include <libretro.h>

#include "../../mednafen-types.h"
#include "../cart.h"
#include "host.h"

/* The longest the frontend goes without hearing of the time, in SH-2 cycles */
#define HOST_QUANTUM 1000

extern retro_log_printf_t log_cb;

/* ss.c */
extern int32_t SH7095_mem_timestamp;
unsigned SCU_GetCartWaits(uint32_t A);

static const struct ss_host_cart *Host;

/* Timestamps start again with each frame */
static int64_t FrameStart;

static MDFN_HOT void Host_Read16_DB(uint32_t A, uint16_t *DB)
{
   *DB = Host->read(Host->handle, FrameStart + SH7095_mem_timestamp, A & ~1U, SCU_GetCartWaits(A));
}

static MDFN_HOT void Host_Write8_DB(uint32_t A, uint16_t *DB)
{
   Host->write(Host->handle, FrameStart + SH7095_mem_timestamp, A, *DB, (A & 1) ? 1 : 2, SCU_GetCartWaits(A));
}

static MDFN_HOT void Host_Write16_DB(uint32_t A, uint16_t *DB)
{
   Host->write(Host->handle, FrameStart + SH7095_mem_timestamp, A & ~1U, *DB, 3, SCU_GetCartWaits(A));
}

static int32_t Update(int32_t timestamp)
{
   Host->run(Host->handle, FrameStart + timestamp);
   return timestamp + HOST_QUANTUM;
}

static void AdjustTS(const int32_t delta)
{
   FrameStart -= delta;
}

static MDFN_COLD void Reset(bool powering_up)
{
   Host->reset(Host->handle, powering_up);
}

void CART_Host_Set(const struct ss_host_cart *host)
{
   Host = host;
}

bool CART_Host_Init(struct CartInfo *c)
{
   if(!Host)
   {
      log_cb(RETRO_LOG_ERROR, "The frontend has no cartridge of its own to put in.\n");
      return false;
   }

   FrameStart = 0;

   CartInfo_CS01_SetRW8W16(c, 0x02000000, 0x04FFFFFF, Host_Read16_DB, Host_Write8_DB, Host_Write16_DB);

   c->Reset        = Reset;
   c->EventHandler = Update;
   c->AdjustTS     = AdjustTS;

   return true;
}
