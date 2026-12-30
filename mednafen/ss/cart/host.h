/******************************************************************************/
/* Mednafen Sega Saturn Emulation Module                                      */
/******************************************************************************/
/* host.h - Cartridge emulated by the frontend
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

#ifndef __MDFN_SS_CART_HOST_H
#define __MDFN_SS_CART_HOST_H

#include <stdint.h>
#include <boolean.h>

#include <libretro.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The cartridge slot, as the frontend's cartridge sees it. All calls come
   from the thread that called retro_run, and may take as long as they like.

   clock counts SH-2 cycles from the core's start and never goes back by
   more than what the two CPUs are apart. For an access it is the time at
   the access's end. waits is the SCU's wait setting for the area. */
struct ss_host_cart
{
   void *handle;

   /* A 16-bit read in CS0 or CS1, 0x02000000 to 0x04FFFFFE */
   uint16_t (*read)(void *handle, int64_t clock, uint32_t address, unsigned waits);

   /* A write. lanes: 2 the byte at the even address (data's high half),
      1 the odd one, 3 both. */
   void (*write)(void *handle, int64_t clock, uint32_t address, uint16_t data,
                 unsigned lanes, unsigned waits);

   /* Time went on without an access */
   void (*run)(void *handle, int64_t clock);

   /* SYSRES, or the console switched on */
   void (*reset)(void *handle, bool powering_up);
};

/* const struct ss_host_cart ** -- asked for when the frontend gives "Host" as
   the value of beetle_saturn_cart. The struct has to last until the game is
   unloaded. */
#define SS_ENVIRONMENT_GET_HOST_CART (0x5AC0 | RETRO_ENVIRONMENT_PRIVATE)

struct CartInfo;
void CART_Host_Set(const struct ss_host_cart *host);
bool CART_Host_Init(struct CartInfo *c);

#ifdef __cplusplus
}
#endif

#endif
