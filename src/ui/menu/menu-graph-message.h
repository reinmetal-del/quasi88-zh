#ifndef MENU_GRAPH_MESSAGE_H_INCLUDED
#define MENU_GRAPH_MESSAGE_H_INCLUDED

/*--------------------------------------------------------------
 * 「画面」 タブ
 *--------------------------------------------------------------*/
enum {
	DATA_GRAPH_FRATE,
	DATA_GRAPH_RESIZE,
	DATA_GRAPH_PCG,
	DATA_GRAPH_FONT,
};
static const t_menulabel data_graph[] = {
	{ { " <<< FRAME RATE >>> ",	" 帧率       ",	}, },
	{ { " <<< RESIZE >>> ",		" 画面大小 ",		}, },
	{ { " <<< PCG-8100 >>>",	" PCG-8100 ",		}, },
	{ { " <<< FONT >>> ",		" 字体 ",		}, },
};

static const t_menudata data_graph_frate[] = {
	{ { "60",	"60",	},   1,	},
	{ { "30",	"30",	},   2,	},
	{ { "20",	"20",	},   3,	},
	{ { "15",	"15",	},   4,	},
	{ { "12",	"12",	},   5,	},
	{ { "10",	"10",	},   6,	},
	{ { "6",	"6",	},  10,	},
	{ { "5",	"5",	},  12,	},
	{ { "4",	"4",	},  15,	},
	{ { "3",	"3",	},  20,	},
	{ { "2",	"2",	},  30,	},
	{ { "1",	"1",	},  60,	},
};

static const t_menulabel data_graph_autoskip[] = {
	{ { "Auto frame skip (-autoskip) ",	"启用自动跳帧 (-autoskip) ",	}, },
};

static const t_menudata data_graph_resize[] = {
	{ { " HALF SIZE (-half) ",		" 半尺寸 (-half)     ",	}, SCREEN_SIZE_HALF,	},
	{ { " FULL SIZE (-full) ",		" 标准尺寸 (-full)   ",	}, SCREEN_SIZE_FULL,	},
#ifdef  SUPPORT_DOUBLE
	{ { " DOUBLE SIZE (-double) ",	" 双倍尺寸 (-double) ",	}, SCREEN_SIZE_DOUBLE,	},
#endif
};

static const t_menulabel data_graph_fullscreen[] = {
	{ { "Full Screen (-fullscreen)",	"全屏 (-fullscreen) ",	}, },
};

enum {
	DATA_GRAPH_MISC_15K,
	DATA_GRAPH_MISC_DIGITAL,
	DATA_GRAPH_MISC_NOINTERP
};
static const t_menudata data_graph_misc[] = {
	{ { "Monitor Freq. 15k       (-15k)",		"将显示器频率设为 15k        (-15k)",		}, DATA_GRAPH_MISC_15K,			},
	{ { "Digital Monitor         (-digital)",	"设为数字显示器               (-digital)",	}, DATA_GRAPH_MISC_DIGITAL,		},
	{ { "No reduce interpolation (-nointerp)",	"半尺寸时不进行缩小插值       (-nointerp)",	}, DATA_GRAPH_MISC_NOINTERP,	},
};

static const t_menudata data_graph_misc2[] = {
	{ { "Fill-Line Display       (-noskipline)",	"填补扫描线间隙               (-noskipline)",	}, SCREEN_INTERLACE_NO,		},
	{ { "Skip-Line Display       (-skipline)",		"每隔一行显示                 (-skipline)",		}, SCREEN_INTERLACE_SKIP,	},
	{ { "Interlace Display       (-interlace)",		"隔行显示                     (-interlace)",	}, SCREEN_INTERLACE_YES,	},
};

static const t_menudata data_graph_pcg[] = {
	{ { " Noexist ",	" 无   ",	}, FALSE,	},
	{ { " Exist ",		" 有    ",	}, TRUE,	},
};

static const t_menudata data_graph_font1[2] = {
	{ { " Built-in Font ",		" 内置字体       ",	}, 0,	},
	{ { " Standard Font ",		" 标准字体       ",	}, 0,	},
};
static const t_menudata data_graph_font2[2] = {
	{ { " Hiragana Font ",		" 平假名字体     ",	}, 1,	},
	{ { " 2nd Font ",			" 替代字体       ",	}, 1,	},
};

static const t_menulabel data_graph_hidetext[] = {
	{ { "Hide text screen",	"隐藏文本显示",	}, },
};

#endif /* MENU_GRAPH_MESSAGE_H_INCLUDED */
