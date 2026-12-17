#ifndef _M32_COMPAT_CONIO_H
#define _M32_COMPAT_CONIO_H

#ifdef __cplusplus
extern "C" {
#endif

#define _NOCURSOR     0
#define _SOLIDCURSOR  1
#define _NORMALCURSOR 2

extern void gotoxy(int _x, int _y);
extern void clrscr(void);
extern void textcolor(int _color);
extern void textbackground(int _color);
extern int cprintf(const char *_format, ...);
extern int kbhit(void);
extern int getch(void);
extern int getche(void);
extern void _setcursortype(int _type);
extern int wherex(void);
extern int wherey(void);

#ifdef __cplusplus
}
#endif

#endif /* _M32_COMPAT_CONIO_H */
