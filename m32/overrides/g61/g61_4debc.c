#include <stdint.h>
extern unsigned char g_4c2bc[];
extern unsigned char g_4c9df[];
extern unsigned char g_4c9e4[];
extern unsigned char g_4c9ef[];
extern unsigned char g_4c9f6[];
extern unsigned char g_4c9fc[];
extern unsigned char g_4ca0c[];
extern unsigned char g_4ca10[];
extern unsigned char g_4ca14[];
extern unsigned char g_4ca18[];
extern unsigned char g_4ca19[];
extern unsigned char g_4ca1e[];
extern unsigned char g_4ca23[];
extern unsigned char g_4ca76[];
extern unsigned char g_4cac9[];
extern unsigned char g_4cafb[];
extern unsigned char g_4cb4e[];
extern unsigned char g_4cba2[];
extern unsigned char g_4cbc4[];
extern unsigned char g_4cbc8[];
extern unsigned char g_4cbe2[];
extern unsigned char g_4cc26[];
extern unsigned char g_4cc6e[];
extern unsigned char g_4cc9f[];
extern unsigned char g_4cce6[];
extern unsigned char g_4cd34[];
extern unsigned char g_4cd70[];
extern unsigned char g_4cdb2[];
extern unsigned char g_4cdf4[];
extern unsigned char g_4ce30[];
extern unsigned char g_4ce6f[];
extern unsigned char g_4ceb9[];
extern unsigned char g_4cee8[];
extern unsigned char g_4cf17[];
extern unsigned char g_4cf5d[];
extern unsigned char g_4cf9c[];
extern unsigned char g_4cfd5[];
extern unsigned char g_4d014[];
extern unsigned char g_4d056[];
extern unsigned char g_4d089[];
extern unsigned char g_4d0cb[];
extern unsigned char g_4d0dc[];
extern unsigned char g_4d0e2[];
extern unsigned char g_4d118[];
extern unsigned char g_4d14c[];
extern unsigned char g_4d190[];
extern unsigned char g_4d1dc[];
extern unsigned char g_4d221[];
extern unsigned char g_4d265[];
extern unsigned char g_4d2a3[];
extern unsigned char g_4d2d1[];
extern unsigned char g_4d31f[];
extern unsigned char g_4d323[];
extern unsigned char g_4d368[];
extern unsigned char g_4d3aa[];
extern unsigned char g_4d3ec[];
extern unsigned char g_4d423[];
extern unsigned char g_4d461[];
extern unsigned char g_4d499[];
extern unsigned char g_4d4d9[];
extern unsigned char g_4d52c[];
extern unsigned char g_4d53b[];
extern unsigned char g_4d54a[];
extern unsigned char g_4d559[];
extern unsigned char g_4d568[];
extern unsigned char g_4d577[];
extern unsigned char g_4d586[];
extern unsigned char g_4d595[];
extern unsigned char g_4d5a4[];
extern unsigned char g_4d5a9[];
extern unsigned char g_4d5b8[];
extern unsigned char g_4d5c7[];
extern unsigned char g_4d618[];
extern unsigned char g_4d61a[];
extern unsigned char g_4d663[];
extern unsigned char g_4d6ab[];
extern unsigned char g_4d6f0[];
extern unsigned char g_4d738[];
extern unsigned char g_4d77b[];
extern unsigned char g_4d7c4[];
extern unsigned char g_4d811[];
extern unsigned char g_4d85d[];
extern unsigned char g_4d898[];
extern unsigned char g_4d8d6[];
extern unsigned char g_4d913[];
extern unsigned char g_4d961[];
extern unsigned char g_4d965[];
extern unsigned char g_4d96f[];
extern unsigned char g_4d972[];
extern unsigned char g_4d9c2[];
extern unsigned char g_4da10[];
extern unsigned char g_4da48[];
extern unsigned char g_4da84[];
extern unsigned char g_4daa0[];
extern unsigned char g_4dab5[];
extern unsigned char g_4daca[];
extern unsigned char g_4dadf[];
extern unsigned char g_4daf4[];
extern unsigned char g_4db09[];
extern unsigned char g_4db1e[];
extern unsigned char g_4db33[];
extern unsigned char g_4db48[];
extern unsigned char g_4db50[];
extern unsigned char g_4db65[];
extern unsigned char g_4db86[];
extern unsigned char g_4db9b[];
extern unsigned char g_4dbce[];
extern unsigned char g_4dbef[];
extern unsigned char g_4dc13[];
extern unsigned char g_4dc2b[];
extern unsigned char g_4dc4a[];
extern unsigned char g_4dc6a[];
extern unsigned char g_4dc76[];
extern unsigned char g_4dcad[];
extern unsigned char g_4dcc5[];
extern unsigned char g_4dcfc[];
extern unsigned char g_4dd15[];
extern unsigned char g_4dd61[];
extern unsigned char g_4dda9[];
extern unsigned char g_4ddf9[];
extern unsigned char g_4de49[];
extern unsigned char g_4de99[];
extern unsigned int strlen(const char *);

extern void g_6810c(char *, const char *);
extern int g_67bfc(char *, const char *, ...);
extern void g_68590(void);
extern int g_687e4(void);
extern int g_68784(void);
extern void g_4fedc(void *, int);
extern void g_683d0(int);
extern void g_683ac(int);
extern void g_68264(int, int);
extern int g_68bb0(const char *, ...);
extern int g_692a4(unsigned int, void *);
extern int g_4c02c(void *, char *);
extern int g_4c2cc(void *, char *, int, int, int, int, int, int, int);
extern int g_674ac(const char *, const char *);
extern void *g_67134(const char *, const char *);
extern int g_69318(void *, const char *, ...);
extern int g_673d8(void *);

struct diskfree_t {
    unsigned short total_clusters;
    unsigned short avail_clusters;
    unsigned short sectors_per_cluster;
    unsigned short bytes_per_sector;
};

#define S(a) ((const char *)(a))

#define DRAW_BANNER() \
    g_68590(); \
    while (g_687e4()) \
        g_68784(); \
    g_683d0(1); \
    g_683ac(14); \
    g_68264(1, 1); \
    g_68bb0(S(g_4ca23)); \
    g_68264(1, 2); \
    g_68bb0(S(g_4ca76)); \
    g_68264(1, 3); \
    g_68bb0(S(g_4ca23)); \
    g_683d0(0)

int t_4debc(void *obj, int serial, int needed_bytes, int auto_mode, int has_zip, unsigned char card_mask)
{
    char serial_str[0x100];
    char f_name[0x100];
    char f_addr[0x100];
    char f_city[0x100];
    char f_state[0x100];
    char f_zip[0x100];
    char f_country[0x100];
    char f_phone[0x100];
    char f_email[0x100];
    char f_code[0x100];
    char f_card[0x400];
    char f_expire[0x100];
    const char *card_names[5];
    int card_en[5];
    char card_chk[5][0x100];
    int card_col[5];
    char card_line[0x100];
    struct diskfree_t df;
    int key = 0;
    int field = 0;
    int form_y = 12;
    int err_field = 0;
    int draw_form = 1;
    int num_cards;
    int card_sel;
    int encrypt_cc;
    int i;
    char ch;
    void *fp;

    card_names[0] = S(g_4c9df);
    card_names[1] = S(g_4c9e4);
    card_names[2] = S(g_4c9ef);
    card_names[3] = S(g_4c9f6);
    card_names[4] = S(g_4c9fc);

    num_cards = 0;
    encrypt_cc = 0;
    if (card_mask & 1) { card_en[0] = 1; num_cards++; } else card_en[0] = 0;
    if (card_mask & 2) { card_en[1] = 1; num_cards++; } else card_en[1] = 0;
    if (card_mask & 4) { card_en[2] = 1; num_cards++; } else card_en[2] = 0;
    if (card_mask & 8) { card_en[3] = 1; num_cards++; } else card_en[3] = 0;
    if (card_mask & 16) { card_en[4] = 1; num_cards++; } else card_en[4] = 0;

    f_name[0] = 0;
    f_addr[0] = 0;
    f_city[0] = 0;
    f_state[0] = 0;
    f_zip[0] = 0;
    f_country[0] = 0;
    f_phone[0] = 0;
    f_email[0] = 0;
    serial_str[0] = 0;
    f_code[0] = 0;
    f_card[0] = 0;
    f_expire[0] = 0;

    for (i = 0; i <= 4; i++) {
        card_chk[i][0] = 0;
        card_col[i] = 15;
    }

    *(int *)(card_line + 0) = *(const int *)g_4ca0c;
    *(int *)(card_line + 4) = *(const int *)g_4ca10;
    *(int *)(card_line + 8) = *(const int *)g_4ca14;
    card_line[12] = *(const char *)g_4ca18;

    for (i = 0; i <= 4; i++) {
        if (card_en[i] == 1) {
            g_6810c(card_line, S(g_4ca19));
            card_col[i] = strlen(card_line) - 1;
            g_6810c(card_line, card_names[i]);
        }
    }

    if (auto_mode == 1) {
        g_67bfc(serial_str, S(g_4ca1e), serial);
        encrypt_cc = 0;
    } else {
        g_68590();
        while (g_687e4())
            g_68784();
        g_4fedc(obj, 1);
        g_4fedc(obj, 0);
        g_4fedc(obj, 3);
        g_4fedc(obj, 2);

        g_683d0(1);
        g_683ac(14);
        g_68264(1, 1);
        g_68bb0(S(g_4ca23));
        g_68264(1, 2);
        g_68bb0(S(g_4ca76));
        g_68264(1, 3);
        g_68bb0(S(g_4ca23));
        g_683d0(0);
        g_683ac(9);
        g_68264(1, 5);
        g_68bb0(S(g_4cac9));
        g_68264(1, 6);
        g_683ac(1);
        g_68bb0(S(g_4cafb));
        g_68264(1, 8);
        g_683ac(13);
        g_68bb0(S(g_4cb4e));
        g_68264(1, 9);
        g_683ac(1);
        g_68bb0(S(g_4cafb));
        g_68264(1, 11);
        g_683ac(9);
        g_68bb0(S(g_4cba2));
        g_683ac(0x8e);
        g_68bb0(S(g_4cbc4));
        g_683ac(9);
        g_68bb0(S(g_4cbc8));

        if (needed_bytes == 0) {
            if (has_zip == 0) {
                g_68264(1, 13);
                g_683ac(9);
                g_68bb0(S(g_4cbe2));
                g_68bb0(S(g_4cc26));
                g_683ac(13);
                g_68bb0(S(g_4cc6e));
                g_683ac(9);
                g_68bb0(S(g_4cc9f));
                g_683ac(4);
                g_68264(1, 24);
                g_68bb0(S(g_4cce6));
                g_68784();
                g_683d0(0);
                g_683ac(7);
                g_68590();
                return 2;
            }
            if (has_zip == 1) {
                g_68264(1, 13);
                g_683ac(9);
                g_68bb0(S(g_4cd34));
                g_683ac(11);
                g_68bb0(S(g_4cd70));
                g_683ac(9);
                g_68bb0(S(g_4cdb2));
                g_683ac(4);
                g_68264(1, 24);
                g_68bb0(S(g_4cce6));
                g_68784();
                g_683d0(0);
                g_683ac(7);
                g_68590();
                return 2;
            }
        }

        g_68264(1, 13);
        g_683ac(9);
        g_68bb0(S(g_4cdf4));
        g_683ac(13);
        g_68bb0(S(g_4ce30));

        do {
            ch = g_68784();
        } while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N');

        if (ch == 'N' || ch == 'n') {
            DRAW_BANNER();
            g_683ac(9);
            g_68264(1, 5);
            g_68bb0(S(g_4cac9));
            g_68264(1, 6);
            g_683ac(1);
            g_68bb0(S(g_4cafb));
            g_68264(1, 8);
            g_683ac(9);
            g_68bb0(S(g_4ce6f));
            g_683ac(13);
            g_68bb0(S(g_4ceb9));
            g_683ac(4);
            g_68264(1, 24);
            g_68bb0(S(g_4cce6));
            g_68784();
            g_68590();
            return 2;
        }

        DRAW_BANNER();
        g_683ac(9);
        g_68264(1, 5);
        g_68bb0(S(g_4cee8));
        g_68264(1, 6);
        g_683ac(1);
        g_68bb0(S(g_4cafb));
        g_68264(1, 8);
        g_683ac(9);
        g_68bb0(S(g_4cf17));
        g_4fedc(obj, 1);
        g_68bb0(S(g_4cf5d));
        g_683ac(13);
        g_68bb0(S(g_4cf9c));

        do {
            ch = g_68784();
        } while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N');

        if (ch == 'Y' || ch == 'y') {
            if (g_692a4(0, &df) == 0) {
                unsigned int free_bytes = (unsigned int)df.avail_clusters * df.bytes_per_sector * df.sectors_per_cluster;
                if ((unsigned int)needed_bytes >= free_bytes) {
                    DRAW_BANNER();
                    g_683ac(9);
                    g_68264(1, 5);
                    g_68bb0(S(g_4cee8));
                    g_68264(1, 6);
                    g_683ac(1);
                    g_68bb0(S(g_4cafb));
                    g_68264(1, 8);
                    g_683ac(9);
                    g_68bb0(S(g_4cfd5));
                    g_68bb0(S(g_4d014), needed_bytes / 1024);
                    g_683ac(13);
                    g_68bb0(S(g_4d056));
                    do {
                        ch = g_68784();
                    } while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N');
                    if (ch == 'n' || ch == 'N') {
                        g_683d0(0);
                        g_683ac(7);
                        g_68590();
                        return 0;
                    }
                }
            }

            {
                char expected_code[0x100];
                int ok;
                DRAW_BANNER();
                g_683ac(9);
                g_68264(1, 5);
                g_68bb0(S(g_4cee8));
                g_68264(1, 6);
                g_683ac(1);
                g_68bb0(S(g_4cafb));
                g_68264(1, 8);
                g_683ac(9);
                g_68bb0(S(g_4d089));
                g_683ac(13);
                g_68264(33, 10);
                g_68bb0(S(g_4d0cb));

                g_67bfc(expected_code, S(g_4d0dc), serial);
                ok = g_4c02c(obj, expected_code);

                do {
                    key = g_4c2cc(obj, f_code, 10, 35, 10, 13, 5, 0, 0);
                } while (key != 13 && key != 27);

                if (key == 27)
                    goto canceled;

                if (g_674ac(f_code, expected_code) != 0 || ok == 0) {
                wrong_code:
                    DRAW_BANNER();
                    g_683ac(9);
                    g_68264(1, 5);
                    g_68bb0(S(g_4cee8));
                    g_68264(1, 6);
                    g_683ac(1);
                    g_68bb0(S(g_4cafb));
                    g_68264(1, 8);
                    g_683ac(9);
                    g_68bb0(S(g_4d0e2));
                    goto exit_cancel;
                }

                if (g_674ac(f_code, expected_code) != 0)
                    goto wrong_code;
                DRAW_BANNER();
                g_68264(1, 5);
                g_683ac(0x8e);
                g_68bb0(S(g_4d118));
                if (g_674ac(f_code, expected_code) != 0)
                    goto wrong_code;
                g_68264(1, 6);
                g_683ac(1);
                g_68bb0(S(g_4cafb));
                g_68264(1, 8);
                g_683ac(9);
                g_68bb0(S(g_4d14c));
                g_68bb0(S(g_4d190));
                g_68bb0(S(g_4d1dc));
                g_68bb0(S(g_4d221));
                g_68bb0(S(g_4d265));
                g_683ac(13);
                g_68bb0(S(g_4d2a3));
                if (g_674ac(f_code, expected_code) != 0)
                    goto wrong_code;
                g_683ac(4);
                g_68264(1, 24);
                g_68bb0(S(g_4d2d1));
                g_68784();
                if (ok != 1)
                    goto wrong_code;
                g_68590();
                while (g_687e4())
                    g_68784();
                return 1;
            }
        }

        g_67bfc(serial_str, S(g_4ca1e), serial);
        DRAW_BANNER();
        g_683ac(9);
        g_68264(1, 5);
        g_68bb0(S(g_4cee8));
        g_68264(1, 6);
        g_683ac(1);
        g_68bb0(S(g_4cafb));

        form_top:
            if (err_field > 0) {
                g_683ac(0x8e);
                g_68264(12, form_y + err_field - 1);
                g_68bb0(S(g_4d31f));
            }
            g_68264(1, 8);
            g_683ac(9);
            g_68bb0(S(g_4d323));
            g_68bb0(S(g_4d368));
            g_68bb0(S(g_4d3aa));
            g_683ac(4);
            if (err_field == 0) {
                g_68bb0(S(g_4d3ec));
            } else {
                g_68bb0(S(g_4d423));
                do {
                    ch = g_68784();
                } while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N');
                if (ch == 'N' || ch == 'n') {
                canceled:
                    DRAW_BANNER();
                    g_683ac(9);
                    g_68264(1, 5);
                    g_68bb0(S(g_4cee8));
                    g_68264(1, 6);
                    g_683ac(1);
                    g_68bb0(S(g_4cafb));
                    g_68264(1, 8);
                    g_683ac(9);
                    g_68bb0(S(g_4d461));
                exit_cancel:
                    g_683ac(13);
                    g_68bb0(S(g_4ceb9));
                    g_683ac(4);
                    g_68264(1, 24);
                    g_68bb0(S(g_4cce6));
                    g_68784();
                    g_68590();
                    return 2;
                }
                g_683ac(4);
                g_68bb0(S(g_4d499));
            }

            if (err_field > 0) {
                g_683ac(13);
                g_68264(12, form_y + err_field - 1);
                g_68bb0(S(g_4d31f));
                field = err_field - 1;
                err_field = 0;
            }

            if (draw_form == 1) {
                g_68264(1, form_y++);
                g_683ac(5);
                g_68bb0(S(g_4d4d9));
                g_68264(1, form_y);
                g_683ac(13);
                draw_form = 0;
                g_68bb0(S(g_4d52c));
                g_68bb0(S(g_4d53b));
                g_68bb0(S(g_4d54a));
                g_68bb0(S(g_4d559));
                g_68bb0(S(g_4d568));
                g_68bb0(S(g_4d577));
                g_68bb0(S(g_4d586));
                g_68bb0(S(g_4d595));
                g_68bb0(S(g_4d5a4), card_line);
                g_68bb0(S(g_4d5a9));
                g_68bb0(S(g_4d5b8));
                g_683ac(5);
                g_68bb0(S(g_4d5c7));
            }

            card_sel = 1;
            do {
                switch (field) {
                case 0:
                    key = g_4c2cc(obj, f_name, 60, 14, form_y, 13, 5, 0, 0);
                    break;
                case 1:
                    key = g_4c2cc(obj, f_addr, 60, 14, form_y + 1, 13, 5, 0, 0);
                    break;
                case 2:
                    key = g_4c2cc(obj, f_city, 60, 14, form_y + 2, 13, 5, 0, 0);
                    break;
                case 3:
                    key = g_4c2cc(obj, f_state, 60, 14, form_y + 3, 13, 5, 0, 0);
                    break;
                case 4:
                    key = g_4c2cc(obj, f_zip, 60, 14, form_y + 4, 13, 5, 0, 0);
                    break;
                case 5:
                    key = g_4c2cc(obj, f_country, 60, 14, form_y + 5, 13, 5, 0, 0);
                    break;
                case 6:
                    key = g_4c2cc(obj, f_phone, 60, 14, form_y + 6, 13, 5, 0, 0);
                    break;
                case 7:
                    key = g_4c2cc(obj, f_email, 60, 14, form_y + 7, 13, 5, 0, 0);
                    break;
                case 8:
                    for (;;) {
                        int rem = card_sel;
                        int idx;
                        int was_set;
                        for (idx = 0; idx <= 4; idx++) {
                            if (card_en[idx] == 1) {
                                rem--;
                                if (rem <= 0)
                                    break;
                            }
                        }
                        if (card_chk[idx][0] != 0)
                            was_set = 1;
                        else
                            was_set = 0;
                        key = g_4c2cc(obj, card_chk[idx], 1, card_col[idx], form_y + 8, 13, 5, 0, 1);
                        if (key == 27)
                            break;
                        if (key == 0x4b) {
                            card_sel--;
                            if (card_sel == 0)
                                card_sel = num_cards;
                        } else if (key == 0x4d) {
                            card_sel++;
                            if (card_sel > num_cards)
                                card_sel = 1;
                        } else if (key == 0x48) {
                            field--;
                            key = 0;
                            break;
                        } else if (key == 0x50 || key == 13 || key == 9) {
                            field++;
                            key = 0;
                            break;
                        } else if (was_set == 1 && card_chk[idx][0] == ' ') {
                            for (i = 0; i <= 4; i++) {
                                card_chk[i][0] = 0;
                                if (card_en[i] == 1) {
                                    g_68264(card_col[i], form_y + 8);
                                    g_68bb0(S(g_4c2bc));
                                }
                            }
                        } else if (was_set == 0 && card_chk[idx][0] != 0) {
                            card_chk[idx][0] = 'x';
                            for (i = 0; i <= 4; i++) {
                                if (i != idx) {
                                    card_chk[i][0] = 0;
                                    if (card_en[i] == 1) {
                                        g_68264(card_col[i], form_y + 8);
                                        g_68bb0(S(g_4c2bc));
                                    }
                                } else {
                                    g_68264(card_col[i], form_y + 8);
                                    g_68bb0(S(g_4d618));
                                }
                            }
                        } else if (was_set == 1 && card_chk[idx][0] != 0) {
                            card_chk[idx][0] = 'x';
                        }
                    }
                    break;
                case 9:
                    key = g_4c2cc(obj, f_card, 20, 14, form_y + 9, 13, 5, 1, 0);
                    break;
                case 10:
                    key = g_4c2cc(obj, f_expire, 10, 14, form_y + 10, 13, 5, 0, 0);
                    break;
                }
                if (key == 0x48) {
                    field--;
                    if (field < 0)
                        field = 10;
                }
                if (key == 0x50 || key == 13 || key == 9) {
                    field++;
                    if (field > 10)
                        field = 0;
                }
            } while (key != 27);

            if (f_expire[0] == 0)
                err_field = 11;
            {
                unsigned char bad = 0;
                if (strlen(f_card) <= 9 || strlen(f_card) > 20)
                    bad = 1;
                if (bad)
                    err_field = 10;
            }
            {
                unsigned char bad = 0;
                if (strlen(f_card) <= 9 || strlen(f_card) > 20)
                    bad = 1;
                if (bad)
                    err_field = 10;
            }
            if (f_card[0] == 0)
                err_field = 10;
            {
                int cnt = 0;
                for (i = 0; i <= 4; i++) {
                    if (card_en[i] == 1 && card_chk[i][0] != 0)
                        cnt++;
                }
                if (cnt == 0)
                    err_field = 9;
            }
            if (f_country[0] == 0)
                err_field = 6;
            if (f_city[0] == 0)
                err_field = 3;
            if (f_addr[0] == 0)
                err_field = 2;
            if (f_name[0] == 0)
                err_field = 1;
        if (err_field > 0)
            goto form_top;

        DRAW_BANNER();
        g_683ac(9);
        g_68264(1, 5);
        g_68bb0(S(g_4cee8));
        g_68264(1, 6);
        g_683ac(1);
        g_68bb0(S(g_4cafb));
        g_68264(1, 8);
        g_683ac(9);
        g_68bb0(S(g_4d61a));
        g_68bb0(S(g_4d663));
        g_68bb0(S(g_4d6ab));
        g_68bb0(S(g_4d6f0));
        g_683ac(13);
        g_68bb0(S(g_4d738));

        do {
            ch = g_68784();
        } while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N');

        if (ch == 'Y' || ch == 'y')
            encrypt_cc = 1;
        else
            encrypt_cc = 0;

        DRAW_BANNER();
        g_683ac(9);
        g_68264(1, 5);
        g_68bb0(S(g_4cee8));
        g_68264(1, 6);
        g_683ac(1);
        g_68bb0(S(g_4cafb));
        g_68264(1, 8);
        g_683ac(9);
        g_68bb0(S(g_4d77b));
        g_68bb0(S(g_4d7c4));
        g_68bb0(S(g_4d811));
        g_68bb0(S(g_4d85d));
        g_68bb0(S(g_4d898));
        g_68bb0(S(g_4d8d6));
        g_683ac(13);
        g_68bb0(S(g_4d2a3));
        g_683ac(4);
        g_68264(1, 24);
        g_68bb0(S(g_4d913));
        g_68784();
    }

    fp = g_67134(S(g_4d965), S(g_4d961));
    if (fp == 0) {
        g_683d0(0);
        g_683ac(7);
        g_68590();
        return 0;
    }

    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4d972));
    g_69318(fp, S(g_4d9c2));
    g_69318(fp, S(g_4d972));
    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4da10));
    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4da48));
    g_69318(fp, S(g_4da84));
    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4daa0), f_name);
    g_69318(fp, S(g_4dab5), f_addr);
    g_69318(fp, S(g_4daca), f_city);
    g_69318(fp, S(g_4dadf), f_state);
    g_69318(fp, S(g_4daf4), f_zip);
    g_69318(fp, S(g_4db09), f_country);
    g_69318(fp, S(g_4db1e), f_phone);
    g_69318(fp, S(g_4db33), f_email);
    g_69318(fp, S(g_4d96f));

    for (i = 0; i <= 4; i++) {
        if (card_en[i] == 1 && card_chk[i][0] == 'x')
            card_line[card_col[i] - 1] = 'x';
    }
    g_69318(fp, S(g_4db48), card_line);

    if (encrypt_cc == 0) {
        g_69318(fp, S(g_4db50), f_card);
    } else {
        g_4fedc(obj, 0);
        g_4c02c(obj, f_card);
        g_69318(fp, S(g_4db65), f_card);
    }

    g_69318(fp, S(g_4db86), f_expire);
    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4db9b), serial_str);
    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4d972));
    g_69318(fp, S(g_4dbce));
    g_69318(fp, S(g_4dbef));
    g_69318(fp, S(g_4dc13));
    g_69318(fp, S(g_4dc2b));
    g_69318(fp, S(g_4dc4a));
    g_69318(fp, S(g_4d972));
    g_673d8(fp);

    fp = g_67134(S(g_4dc6a), S(g_4d961));
    if (fp == 0) {
        g_683d0(0);
        g_683ac(7);
        g_68590();
        return 0;
    }

    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4d972));
    g_69318(fp, S(g_4d9c2));
    g_69318(fp, S(g_4d972));
    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4dc76));
    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4dcad));
    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4daa0), f_name);
    g_69318(fp, S(g_4dab5), f_addr);
    g_69318(fp, S(g_4daca), f_city);
    g_69318(fp, S(g_4dadf), f_state);
    g_69318(fp, S(g_4daf4), f_zip);
    g_69318(fp, S(g_4db09), f_country);
    g_69318(fp, S(g_4db1e), f_phone);
    g_69318(fp, S(g_4db33), f_email);
    g_69318(fp, S(g_4dcc5));
    g_69318(fp, S(g_4dcfc));
    g_69318(fp, S(g_4dd15));
    g_69318(fp, S(g_4dd61));
    g_69318(fp, S(g_4dda9));
    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4ddf9));
    g_69318(fp, S(g_4de49));
    g_69318(fp, S(g_4de49));
    g_69318(fp, S(g_4de49));
    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4db9b), serial_str);
    g_69318(fp, S(g_4d96f));
    g_69318(fp, S(g_4d972));
    g_69318(fp, S(g_4dbce));
    g_69318(fp, S(g_4dbef));
    g_69318(fp, S(g_4dc13));
    g_69318(fp, S(g_4dc2b));
    g_69318(fp, S(g_4de99));
    g_69318(fp, S(g_4d972));
    g_673d8(fp);

    if (auto_mode != 1) {
        g_683d0(0);
        g_683ac(7);
        g_68590();
        return 0;
    }
    return 0;
}

const char t_4fccd[526] =
    "AZXWVRHYLO\0"
    "QPIEJFBCMO\0"
    "2S3G4J5K6B\0"
    "8976405312\0"
    "GFJDKEOWPX\0"
    "CD8WF7YJ42\0"
    "65BRAZIL97\0"
    "123GUIMO45\0"
    "1D368IRENM\0"
    "AM4KRIUHGF\0"
    "46CO093ABD\0"
    "JACKINBOX7\0"
    "321CHRIS75\0"
    "AMOJU12435\0"
    "3QU2TV1ZOL\0"
    "XYZABDECFG\0"
    "HJIKMLNPOQ\0"
    "7D5G8HKL13\0"
    "SLFO432XPW\0"
    "MN347BULET\0"
    "LHS3UTZ0NV\0"
    "2ZW7N8D3OU\0"
    "OI21AU80YE\0"
    "B6KX17ZG3L\0"
    "PQAOCUBRMD\0"
    "FHSKOEBMZ4\0"
    "5647382910\0"
    "0192837465\0"
    "D12R4E6B8N\0"
    "JG2TRCABPO\0"
    "38942O1657\0"
    "A4J3TE5F1G\0"
    "E5J3TA4F1G\0"
    "D13R4E6B8N\0"
    "5192837460\0"
    "FHSK0EBMZ4\0"
    "B8KX17ZG3L\0"
    "IO21AU80YE\0"
    "2ZW7M8D3OU\0"
    "LHS0UTZ3NV\0"
    "N347BULETA\0"
    "7D5G8KHL13\0"
    "123CHRIS75\0"
    "7JACKINBOX\0"
    "45GUIMO678\0"
    "9754BRAZIL\0"
    "9765BRAZIL\0"
    "Hacking?";
