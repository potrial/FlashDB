#ifndef __USR_IWDG_H
#define __USR_IWDG_H

#define ENABLE_IWDG

#ifdef ENABLE_IWDG
#define WDR() IWDG_ReloadKey()
void iwdg_init(void);
void iwdg_handle(void);
#else
#define WDR()
#define iwdg_init()
#define iwdg_handle()
#endif

#endif
