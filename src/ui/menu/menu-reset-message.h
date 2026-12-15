#ifndef MENU_RESET_MESSAGE_H_INCLUDED
#define MENU_RESET_MESSAGE_H_INCLUDED

/*--------------------------------------------------------------
 * 「リセット」 タブ
 *--------------------------------------------------------------*/
enum {
	DATA_RESET_CURRENT,
	DATA_RESET_BASIC,
	DATA_RESET_CLOCK,
	DATA_RESET_VERSION,
	DATA_RESET_DIPSW,
	DATA_RESET_DIPSW_BTN,
	DATA_RESET_SOUND,
	DATA_RESET_EXTRAM,
	DATA_RESET_JISHO,
	DATA_RESET_NOTICE,
	DATA_RESET_DIPSW_SET,
	DATA_RESET_DIPSW_QUIT,
	DATA_RESET_BOOT,
	DATA_RESET_NOW,
	DATA_RESET_INFO
};
static const t_menulabel data_reset[] = {
	{ { " Current Mode : ",			" 当前模式 ：",					}, },
	{ { " BASIC MODE ",				" BASIC 模式 ",					}, },
	{ { " CPU CLOCK ",				" CPU 时钟 ",					}, },
	{ { " ROM VERSION ",			" ROM 版本 ",					}, },
	{ { " DIP-Switch ",				" 拨码开关 ",				}, },
	{ { " Setting ",				" 设置 ",							}, },
	{ { " Sound Board",				" 声卡 ",					}, },
	{ { " ExtRAM",					" 扩展RAM ",						}, },
	{ { " Dict.ROM",				" 词典ROM ",						}, },
	{ { "(*) When checked, Real CPU clock depend on the 'CPU'-TAB setting. ",	"(＊) 勾选后，实际时钟仍由『CPU』标签设置决定",	}, },
	{ { " <<< DIP-SW Setting >>> ",	" <<< 拨码开关设置 >>> ",	}, },
	{ { " EXIT ",					" 返回 ",							}, },
	{ { " BOOT ",					" 启动 ",							}, },
	{ { " RESET now ! ",			" 按此设置重置 ",			}, },
	{ { " (Without a reset, the setting is not applied.) ",						" （不执行重置，设置不会生效）",									}, },
};

static const t_menudata data_reset_basic[] = {
	{ { " N88 V2  ",	" N88 V2  ",	}, BASIC_V2,	},
	{ { " N88 V1H ",	" N88 V1H ",	}, BASIC_V1H,	},
	{ { " N88 V1S ",	" N88 V1S ",	}, BASIC_V1S,	},
	{ { " N       ",	" N       ",	}, BASIC_N,		},
};

static const t_menudata data_reset_clock[] = {
	{ { " 4MHz ",		" 4MHz ",		}, CLOCK_4MHZ,	},
	{ { " 8MHz ",		" 8MHz ",		}, CLOCK_8MHZ,	},
};

static const t_menulabel data_reset_clock_async[] = {
	{ { "Async (*) ",	"非联动 (＊) ",	}, },
};

static const t_menudata data_reset_version[] = {
	{ { "Default",	" 默认值",	}, 0,	},
	{ { "  1.0",	"  1.0",	}, '0',	},
	{ { "  1.1",	"  1.1",	}, '1',	},
	{ { "  1.2",	"  1.2",	}, '2',	},
	{ { "  1.3",	"  1.3",	}, '3',	},
	{ { "  1.4",	"  1.4",	}, '4',	},
	{ { "  1.5",	"  1.5",	}, '5',	},
	{ { "  1.6",	"  1.6",	}, '6',	},
	{ { "  1.7",	"  1.7",	}, '7',	},
	{ { "  1.8",	"  1.8",	}, '8',	},
	{ { "  1.9*",	"  1.9*",	}, '9',	},
};

static const t_menulabel data_reset_boot[] = {
	{ { " Boot from DISK  ",	"  磁盘 ",	}, },
	{ { " Boot from ROM   ",	"  ROM   ",	}, },
};

static const t_menudata data_reset_sound[] = {
	{ { " Sound board    (OPN)  ",	" 声卡     (OPN)  ",	}, SOUND_I,		},
	{ { " Sound board II (OPNA) ",	" 声卡 II  (OPNA) ",	}, SOUND_II,	},
};

static const t_menudata data_reset_extram[] = {
	{ { " Nothing ",	" 无      ",	},  0,	},
	{ { "    128KB",	"    128KB",	},  1,	},
	{ { "    256KB",	"    256KB",	},  2,	},
	{ { "    384KB",	"    384KB",	},  3,	},
	{ { "    512KB",	"    512KB",	},  4,	},
	{ { "      1MB",	"      1MB",	},  8,	},
	{ { " 1M+128KB",	" 1M+128KB",	},  9,	},
	{ { " 1M+256KB",	" 1M+256KB",	}, 10,	},
	{ { "      2MB",	"      2MB",	}, 16,	},
};

static const t_menudata data_reset_jisho[] = {
	{ { " no-jisho ",	" 无   ",		}, 0,	},
	{ { " has jisho ",	" 有   ",		}, 1,	},
};

static const t_menulabel data_reset_current[] = {
	{ { " ExtRAM",		"扩展RAM",		}, },
	{ { "DictROM",		"词典ROM",		}, },
};

static const t_menulabel data_reset_detail[] = {
	{ { " Misc. << ",	" 其他 << ",	}, },
	{ { " Misc. >> ",	" 其他 >> ",	}, },
};


/*--------------------------------------------------------------
 * 「DIP-SW」
 *--------------------------------------------------------------*/
enum {
	DATA_DIPSW_B,
	DATA_DIPSW_R
};
static const t_menulabel data_dipsw[] = {
	{ { " Boot up ",	" 初始设置 ",		}, },
	{ { " RC232C ",		" RS232C 设置 ",	}, },
};


typedef struct {
	char  *str[2];
	int   val;
	const t_menudata *p;
} t_dipsw;




static const t_menudata data_dipsw_b_term[] = {
	{ { "TERMINAL   ",	"终端       ",	}, (0 << 1) | 0,	},
	{ { "BASIC      ",	"BASIC      ",	}, (0 << 1) | 1,	},
};
static const t_menudata data_dipsw_b_ch80[] = {
	{ { "80ch / line",	"80 列      ",	}, (1 << 1) | 0,	},
	{ { "40ch / line",	"40 列      ",	}, (1 << 1) | 1,	},
};
static const t_menudata data_dipsw_b_ln25[] = {
	{ { "25line/scrn",	"25 行      ",	}, (2 << 1) | 0,	},
	{ { "20line/scrn",	"20 行      ",	}, (2 << 1) | 1,	},
};
static const t_menudata data_dipsw_b_boot[] = {
	{ { "DISK       ",	"磁盘       ",	}, FALSE,			},
	{ { "ROM        ",	"ROM        ",	}, TRUE,			},
};

static const t_dipsw data_dipsw_b[] = {
	{ { "BOOT MODE           :",	"启动模式           ：",	},  1,	data_dipsw_b_term,	},
	{ { "Chars per Line      :",	"每行字符数         ：",	},  2,	data_dipsw_b_ch80,	},
	{ { "Lines per screen    :",	"每屏行数           ：",	},  3,	data_dipsw_b_ln25,	},
};
static const t_dipsw data_dipsw_b2[] = {
	{ { "Boot Up from        :",	"系统启动来源       ：",	}, -1,	data_dipsw_b_boot,	},
};



static const t_menudata data_dipsw_r_baudrate[] = {
	{ {    "75",	"75",		}, 0,	},
	{ {   "150",	"150",		}, 1,	},
	{ {   "300",	"300",		}, 2,	},
	{ {   "600",	"600",		}, 3,	},
	{ {  "1200",	"1200",		}, 4,	},
	{ {  "2400",	"2400",		}, 5,	},
	{ {  "4800",	"4800",		}, 6,	},
	{ {  "9600",	"9600",		}, 7,	},
	{ { "19200",	"19200",	}, 8,	},
};


static const t_menudata data_dipsw_r_hdpx[] = {
	{ { "HALF       ",	"半双工     ",	}, (0 << 1) | 0,	},
	{ { "FULL       ",	"全双工     ",	}, (0 << 1) | 1,	},
};
static const t_menudata data_dipsw_r_xprm[] = {
	{ { "Enable     ",	"启用       ",	}, (1 << 1) | 0,	},
	{ { "Disable    ",	"禁用       ",	}, (1 << 1) | 1,	},
};
static const t_menudata data_dipsw_r_st2b[] = {
	{ { "2 bit      ",	"2 bit      ",	}, (2 << 1) | 0,	},
	{ { "1 bit      ",	"1 bit      ",	}, (2 << 1) | 1,	},
};
static const t_menudata data_dipsw_r_dt8b[] = {
	{ { "8 bit      ",	"8 bit      ",	}, (3 << 1) | 0,	},
	{ { "7 bit      ",	"7 bit      ",	}, (3 << 1) | 1,	},
};
static const t_menudata data_dipsw_r_sprm[] = {
	{ { "Enable     ",	"启用       ",	}, (4 << 1) | 0,	},
	{ { "Disable    ",	"禁用       ",	}, (4 << 1) | 1,	},
};
static const t_menudata data_dipsw_r_pdel[] = {
	{ { "Enable     ",	"启用       ",	}, (5 << 1) | 0,	},
	{ { "Disable    ",	"禁用       ",	}, (5 << 1) | 1,	},
};
static const t_menudata data_dipsw_r_enpty[] = {
	{ { "Yes        ",	"有         ",	}, (6 << 1) | 0,	},
	{ { "No         ",	"无         ",	}, (6 << 1) | 1,	},
};
static const t_menudata data_dipsw_r_evpty[] = {
	{ { "Even       ",	"偶数       ",	}, (7 << 1) | 0,	},
	{ { "Odd        ",	"奇数       ",	}, (7 << 1) | 1,	},
};

static const t_menulabel data_dipsw_r2[] = {
	{ { "Baud Rate (BPS)     :",	"通信速度［波特］   ：",	}, },
};
static const t_dipsw data_dipsw_r[] = {
	{ { "Duplex              :",	"通信方式           ：",	}, 5 + 8,	data_dipsw_r_hdpx,	},
	{ { "X parameter         :",	"X 参数             ：",	}, 4 + 8,	data_dipsw_r_xprm,	},
	{ { "Stop Bit            :",	"停止位长度         ：",	}, 3 + 8,	data_dipsw_r_st2b,	},
	{ { "Data Bit            :",	"数据位长度         ：",	}, 2 + 8,	data_dipsw_r_dt8b,	},
	{ { "S parameter         :",	"S 参数             ：",	}, 4,		data_dipsw_r_sprm,	},
	{ { "DEL code            :",	"DEL 码             ：",	}, 5,		data_dipsw_r_pdel,	},
	{ { "Patiry Check        :",	"奇偶校验           ：",	}, 0 + 8,	data_dipsw_r_enpty,	},
	{ { "Patiry              :",	"校验方式           ：",	}, 1 + 8,	data_dipsw_r_evpty,	},
};

#endif /* MENU_RESET_MESSAGE_H_INCLUDED */
