#ifndef MENU_TOP_MESSAGE_H_INCLUDED
#define MENU_TOP_MESSAGE_H_INCLUDED

/***************************************************************
 * QUASI88 の メニューにて使用する文字列
 ****************************************************************/

/*--------------------------------------------------------------
 * メインメニュー画面
 *--------------------------------------------------------------*/
enum {
	DATA_TOP_RESET,
	DATA_TOP_CPU,
	DATA_TOP_GRAPH,
	DATA_TOP_VOLUME,
	DATA_TOP_DISK,
	DATA_TOP_KEY,
	DATA_TOP_MOUSE,
	DATA_TOP_TAPE,
	DATA_TOP_MISC,
	DATA_TOP_ABOUT
};
static const t_menudata data_top[] = {
	{ { " RESET ",	" 重置   ",	}, DATA_TOP_RESET,	},
	{ { " CPU ",	" CPU  ",	}, DATA_TOP_CPU,	},
	{ { " SCREEN ",	" 显示 ",	}, DATA_TOP_GRAPH,	},
	{ { " VOLUME ",	" 音量 ",	}, DATA_TOP_VOLUME,	},
	{ { " DISK ",	" 磁盘   ",	}, DATA_TOP_DISK,	},
	{ { " KEY ",	" 按键 ",	}, DATA_TOP_KEY,	},
	{ { " MOUSE ",	" 鼠标 ",	}, DATA_TOP_MOUSE,	},
	{ { " TAPE ",	" 磁带 ",	}, DATA_TOP_TAPE,	},
	{ { " MISC ",	" 其他 ",	}, DATA_TOP_MISC,	},
	{ { " ABOUT ",	"※",		}, DATA_TOP_ABOUT,	},
};


enum {
	DATA_TOP_STATUS_TOOLBAR,
	DATA_TOP_STATUS_STATUS,
	DATA_TOP_STATUS_LABEL
};
static const t_menulabel data_top_status[] = {
	{ { "Toolbar",			"  工具栏  ",		} },
	{ { "Status",			"  状态    ",		} },
	{ { "        (F11) ",	"         (F11)",	} },
};


enum {
	DATA_TOP_MONITOR_PAD,
	DATA_TOP_MONITOR_BTN
};
static const t_menulabel data_top_monitor[] = {
	{ { "          ",	"          ",	} },
	{ { "MONITOR ",		"监视器  ",		} },
};


enum {
	DATA_TOP_SAVECFG,
	DATA_TOP_QUIT,
	DATA_TOP_EXIT
};
static const t_menudata data_top_button[] = {
	{ { " Save Cfg.",	" 保存设置 ",	}, DATA_TOP_SAVECFG,	},
	{ { " QUIT(F12) ",	" 退出(F12) ",	}, DATA_TOP_QUIT,		},
	{ { " EXIT(ESC) ",	" 返回(ESC) ",	}, DATA_TOP_EXIT,		},
};


enum {
	DATA_TOP_SAVECFG_TITLE,
	DATA_TOP_SAVECFG_INFO,
	DATA_TOP_SAVECFG_AUTO,
	DATA_TOP_SAVECFG_OK,
	DATA_TOP_SAVECFG_CANCEL
};
static const t_menulabel data_top_savecfg[] = {
	{ { "Save settings in following file. ",	"将当前设置保存到以下配置文件",	} },
	{ { "(Some settings are not saved)    ",	"（部分设置不会保存）              ",	} },
	{ { "Save when QUASI88 exit. ",				"退出时自动保存",							} },
	{ { "   OK   ",								" 保存 ",											} },
	{ { " CANCEL ",								" 取消 ",											} },
};


enum {
	DATA_TOP_QUIT_TITLE,
	DATA_TOP_QUIT_OK,
	DATA_TOP_QUIT_CANCEL
};
static const t_menulabel data_top_quit[] = {
	{ { " *** QUIT NOW, REALLY ? *** ",	"确定要退出吗？",	} },
	{ { "   OK   (F12) ",				" 退出 (F12) ",					} },
	{ { " CANCEL (ESC) ",				" 取消 (ESC) ",					} },
};


static const t_menudata data_quickres_basic[] = {
	{ { "V2 ",	"V2 ",	}, BASIC_V2,	},
	{ { "V1H",	"V1H",	}, BASIC_V1H,	},
	{ { "V1S",	"V1S",	}, BASIC_V1S,	},
	{ { "N",	"N",	}, BASIC_N,		}, /* 非表示… */
};
static const t_menudata data_quickres_clock[] = {
	{ { "4MHz",	"4MHz",	}, CLOCK_4MHZ,	},
	{ { "8MHz",	"8MHz",	}, CLOCK_8MHZ,	},
};
static const t_menulabel data_quickres_reset[] = {
	{ { "RST",	"RST",	} },
};

#endif /* MENU_TOP_MESSAGE_H_INCLUDED */
