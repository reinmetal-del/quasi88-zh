#ifndef MENU_ABOUT_MESSAGE_H_INCLUDED
#define MENU_ABOUT_MESSAGE_H_INCLUDED

/*--------------------------------------------------------------
 * メニューの '*' タブにて表示される情報
 *--------------------------------------------------------------*/

enum {
	DATA_ABOUT_THEMA
};
static const t_menulabel data_about[] = {
	{ { " Thema: ",				" 主题： ",		}, },
};

static const char *data_about_en[] = {
#ifdef USE_SOUND
	"MAME Sound Driver ... Available",
	"   " Q_MAME_COPYRIGHT,
	"@MAMEVER",
#ifdef USE_FMGEN
	"",
	"FM Sound Generator ... Available",
	"   " Q_FMGEN_COPYRIGHT,
	"@FMGENVER",
#endif
#else
	"SOUND OUTPUT ... Not available",
#endif
	"",
#ifdef USE_MONITOR
	"Monitor mode ... Supported",
	"",
#endif

	NULL, /* 終端 */
};


static const char *data_about_jp[] = {
#ifdef USE_SOUND
	"MAME 声音驱动已内置",
	"   " Q_MAME_COPYRIGHT,
	"@MAMEVER",
#ifdef USE_FMGEN
	"",
	"FM 声音生成器已内置",
	"   " Q_FMGEN_COPYRIGHT,
	"@FMGENVER",
#endif
#else
	"サウンド出力 は組み込まれていません",
#endif
	"",
#ifdef USE_MONITOR
	"可以使用监视器模式",
	"",
#endif

	NULL, /* 終端 */
};

static const t_menudata data_about_thema[] = {
	{ { "Light   ",		"浅色   ",		}, MENU_THEMA_LIGHT,	},
	{ { "Dark    ",		"深色   ",		}, MENU_THEMA_DARK,		},
	{ { "Classic ",		"经典   ",		}, MENU_THEMA_CLASSIC,	},
};

#endif /* MENU_ABOUT_MESSAGE_H_INCLUDED */
