#include "types.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowKeyBoardSoft.h"
#include <string.h>

#define TOLOWERCASE(x) (((x) & 0x5F) + 0x20)

char profanity_word_table[258][20] = {
    "adulterine",   " anal ",
    " anus",        "a s s h o l e",
    "asshole",      "assfuker",
    "ass hole",     " ass ",
    "aureol",       "balls",
    "basttard",     "bastard",
    "bisexual",     "biatch",
    " bitch",       "blow",
    "boff ",        "bondage",
    "boner",        "boob",
    "bo0b",         "b0ob",
    "b00b",         "bosch",
    "bosom",        "breast",
    "bugger",       "butthole butt ",
    "capon",        "chink",
    "chinga",       "clart",
    "cleft",        "clitoris",
    "clit",         "clutch",
    "cocksucker",   "cock",
    "coolie",       "coochie",
    "copulate",     " copul ",
    "crap",         "crotch",
    "c--u--m",      "cumm",
    " cum ",        "cunni",
    "cunny",        "cunt",
    "dago",         "damn",
    "dick",         "dike",
    "dildo",        "dingus",
    "dong",         "douche",
    "dumbass",      "eyetie",
    "f u c k",      "f-a-g",
    "faggot",       "fag",
    " fanny ",      "fart",
    "felch",        "fellat",
    "f#ck",         "f#in",
    "f--k",         "f-ck",
    "f^ck",         "f.uck",
    "firk",         "flcuk",
    "fluck",        "foreskin",
    "frig",         "frisky",
    "f-u-c-k",      "f-u",
    "fu--c-k",      "fu-ck",
    "fu_ck",        "fu<k",
    "fuck",         "fuker",
    " fuc ",        " fud ",
    " fuk ",        "fudgepacker",
    "fuhqer",       " fuq ",
    "fvck",         "gamy",
    "ginch",        "glans",
    "gonad",        "gook",
    " hell ",       "hoes",
    " hoe ",        "homo",
    "honkey",       "honkay",
    "hooker",       "hooter",
    "horny",        " ho ",
    " jap ",        "jism",
    "jugs",         " kkk ",
    "kcid",         "kcuf",
    "kike",         "knocker",
    "kraut",        "kunt",
    "labia",        "laid",
    "lezbo",        "marijuana",
    " masterbate ", "mstb",
    "msteb",        "mastb",
    "masteb",       "mstb",
    "mastb",        "mstrb",
    "mastrb",       "mstb",
    "mastb",        "mstib",
    "mastib",       "man/boy",
    "man-boy",      "man/goo",
    "man-goo",      "man goo",
    "maricones",    "menstr",
    "motherfucker", "mutherfucker",
    "muthafucca",   "nambla",
    "negra",        "negro",
    "ni&&a",        "nigga",
    "nigger",       "nignog",
    "nigra",        "nipple",
    " nip ",        "nutsack",
    " orgy ",       "paddy",
    "pecker",       "pedophile",
    " pedo",        "pen1s",
    "penile",       "penis",
    "penetration",  "phuche",
    "phuck",        "p1mp",
    "pimp",         " piss",
    "pms",          "polock",
    "poontang",     "poop",
    "porno",        "porn",
    " prat ",       "prick",
    "prik",         "prosser",
    "prostitute",   "pubic",
    " pud ",        "pussy",
    "puto",         "puta",
    " putz ",       "queer",
    "quiff",        "quim",
    "rape",         " ream ",
    "rectum",       "rim job",
    "rim-job",      "rim/job",
    "riser",        "ruttish",
    "sambo",        "schlong",
    "screw",        "scutz",
    "semen",        "shag",
    "sh!t",         "sh1t",
    "shieeeet",     "sh-t",
    "shitty",       " shit ",
    " shet ",       "shlt",
    " sht ",        "shiznit",
    "shlong",       "shvontz",
    "sex",          "slut",
    "smegma",       " smeg",
    "snatch",       " sodom",
    "sperm",        "spooge",
    "spurm",        "spic",
    "spume",        "squeaker",
    "teat",         "testicle",
    "throb",        "tihs",
    "titties",      "titty tits ",
    " tit ",        "tnuc",
    " transv",      "toute",
    "tumple",       "turd",
    "twat",         "twat",
    " urine ",      "vagina",
    "vagita",       " vag ",
    "vulva",        " wank",
    "wanger",       "weed",
    "wetback",      "whitey",
    "whore",        "wh0r3s",
    "wh0re",        "",
};

u8 soft_keyboard_key_class[7 * 16] = {
    2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 2,  3,  0,  0,  0,  0,  0,  0,  0, 0, 0, 0,
    0, 0, 0, 0, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  0,  0,  0,  2,  3,  0,  0,  0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 2, 3, 0, 0, 0, 0, 0, 0, 0,  0,  0,  0,  0,  0,  0,  0,  2, 3, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 3, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 4, 5, 6, 7,
};

void mask_profanity_words(char *src, char *dst) {
    char buf[264];
    const char *mask = "#!@%#!@%#!@%#!@%#!@%#!@%#!@%#!@%#!@%";
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 pos;
    char *word;

    i = 0;
    buf[0] = ' ';
    while (src[i] != 0) {
        char c = src[i];
        u8 is_letter = 0;
        s32 lc;
        if (c >= 'A' && c <= 'z') {
            is_letter = 1;
        }
        lc = c;
        if (is_letter) {
            lc = TOLOWERCASE(lc);
        }
        dst[i] = c;
        buf[i + 1] = lc;
        i++;
    }
    buf[i + 1] = ' ';
    buf[i + 2] = 0;
    dst[i] = 0;

    for (j = 0; profanity_word_table[j][0] != 0; j++) {
        word = profanity_word_table[j];
        do {
            pos = -1;
            for (k = 0; buf[k] != 0; k++) {
                for (l = k, m = 0; buf[l] == word[m]; l++, m++) {
                    if (word[m + 1] == 0) {
                        pos = k;
                    }
                }
            }
            if (pos >= 0) {
                for (k = 0; word[k] != 0; k++) {
                    if (word[k] != ' ') {
                        buf[pos + k] = mask[k];
                        if (pos + k > 0 && dst[pos + k - 2] != 0) {
                            dst[pos + k - 1] = mask[k];
                        }
                    }
                }
            }
        } while (pos != -1);
    }
}

s32 contains_profanity(char *text) {
    char name[17];
    char masked[17];

    memset(name, 0, sizeof(name));
    memset(masked, 0, sizeof(masked));

    strncpy(name, text, sizeof(name) - 1);
    mask_profanity_words(name, masked);

    return strncmp(name, masked, sizeof(name) - 1);
}

s32 find_chat_keyword(char *s, char (*names)[32], s32 lower) {
    char buf[256];
    s32 len;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    len = 0;
    buf[0] = ' ';
    while (*s != 0) {
        if (lower != 0) {
            u8 alpha = 0;
            if (*s >= 'A' && *s <= 'z') {
                alpha = 1;
            }
            s32 c = *s;
            if (alpha) {
                c = (c & 0x5f) + 0x20;
            }
            buf[len + 1] = c;
        } else {
            buf[len + 1] = *s;
        }
        len++;
        s++;
    }
    buf[len + 1] = ' ';
    buf[len + 2] = (s64)(i = 0);
    for (; names[i][0] != 0; i++) {
        for (j = 0; buf[j] != 0; j++) {
            for (k = j, m = 0; buf[k] == names[i][m]; k++, m++) {
                if (names[i][m + 1] == 0) {
                    return i;
                }
            }
        }
    }
    return -1;
}
