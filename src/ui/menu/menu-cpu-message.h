#ifndef MENU_CPU_MESSAGE_H_INCLUDED
#define MENU_CPU_MESSAGE_H_INCLUDED

/*--------------------------------------------------------------
 * 「CPU」 タブ
 *--------------------------------------------------------------*/
enum {
	DATA_CPU_CPU,
	DATA_CPU_CLOCK,
	DATA_CPU_WAIT,
	DATA_CPU_HELP
};
static const t_menulabel data_cpu[] = {
	{ { " <<< SUB-CPU MODE >>> ",	" 子 CPU 驱动 <变更后建议重置> ",	}, },
	{ { " << CLOCK >> ",			" CPU 时钟 (-clock) ",					}, },
	{ { " << WAIT >> ",				" 速度 (-speed, -nowait) ",					}, },
	{ { " HELP ",					" 说明 ",									}, },
};



static const t_menudata data_cpu_cpu[] = {
	{ { "   0  Run SUB-CPU only during the disk access. (-cpu 0)  ",	"   0  磁盘处理时仅驱动子 CPU                (-cpu 0)  ",	}, 0,	},
	{ { "   1  Run both CPUs during the disk access.    (-cpu 1)  ",	"   1  磁盘处理时驱动两个 CPU                (-cpu 1)  ",	}, 1,	},
	{ { "   2  Always run both CPUs.                    (-cpu 2)  ",	"   2  始终驱动两个 CPU                      (-cpu 2)  ",	}, 2,	},
};


enum {
	DATA_CPU_CLOCK_CLOCK,
	DATA_CPU_CLOCK_MHZ,
	DATA_CPU_CLOCK_INFO
};
static const t_menulabel data_cpu_clock[] = {
	{ { " CLOCK     ",			" 频率 ",					}, },
	{ { "[MHz] ",				"[MHz] ",					}, },
	{ { "(Range = 0.1-999.9) ",	"（范围＝0.1 - 999.9）",	}, },
};
static const t_menudata data_cpu_clock_combo[] = {
	{ { " ( 1MHz) ",	" ( 1MHz) ",	}, (int)(CONST_4MHZ_CLOCK * 1000000.0 / 4),	},
	{ { " ( 2MHz) ",	" ( 2MHz) ",	}, (int)(CONST_4MHZ_CLOCK * 1000000.0 / 2),	},
	{ { "== 4MHz==",	"== 4MHz==",	}, (int)(CONST_4MHZ_CLOCK * 1000000.0),		},
	{ { " ( 8MHz) ",	" ( 8MHz) ",	}, (int)(CONST_8MHZ_CLOCK * 1000000.0),		},
	{ { " (16MHz) ",	" (16MHz) ",	}, (int)(CONST_8MHZ_CLOCK * 1000000.0 * 2),	},
	{ { " (32MHz) ",	" (32MHz) ",	}, (int)(CONST_8MHZ_CLOCK * 1000000.0 * 4),	},
	{ { " (64MHz) ",	" (64MHz) ",	}, (int)(CONST_8MHZ_CLOCK * 1000000.0 * 8),	},
};


enum {
	DATA_CPU_WAIT_NOWAIT,
	DATA_CPU_WAIT_RATE,
	DATA_CPU_WAIT_PERCENT,
	DATA_CPU_WAIT_INFO
};
static const t_menulabel data_cpu_wait[] = {
	{ { "No Wait             ",	"禁用等待            ",		}, },
	{ { " Rate of Speed ",		" 速度比     ",				}, },
	{ { "[%]   ",				"[%]  ",					}, },
	{ { "(Range =   5-5000)  ",	"（范围＝  5 - 5000） ",	}, },
};
static const t_menudata data_cpu_wait_combo[] = {
	{ { "  25",	"  25",	},   25, },
	{ { "  50",	"  50",	},   50, },
	{ { " 100",	" 100",	},  100, },
	{ { " 200",	" 200",	},  200, },
	{ { " 400",	" 400",	},  400, },
	{ { " 800",	" 800",	},  800, },
	{ { "1600",	"1600",	}, 1600, },
};



enum {
	DATA_CPU_MISC_FDCWAIT,
	DATA_CPU_MISC_FDCWAIT_X,
	DATA_CPU_MISC_BLANK,
	DATA_CPU_MISC_HSBASIC,
	DATA_CPU_MISC_HSBASIC_X,
	DATA_CPU_MISC_BLANK2,
	DATA_CPU_MISC_MEMWAIT,
	DATA_CPU_MISC_MEMWAIT_X,
	DATA_CPU_MISC_CMDSING,
};
static const t_menudata data_cpu_misc[] = {
	{ { "FDC Wait ON",			"启用FDC等待     ",		}, DATA_CPU_MISC_FDCWAIT,	},
	{ { "(-fdc_wait)",			"(-fdc_wait)",			}, -1,						},
	{ { "",						"",						}, -1,						},
	{ { "HighSpeed BASIC ON",	"高速BASIC处理 启用 ",	}, DATA_CPU_MISC_HSBASIC,	},
	{ { "(-hsbasic)",			"(-hsbasic)",			}, -1,						},
	{ { "",						"",						}, -1,						},
	{ { "Memory Wait(dummy)",	"模拟内存等待    ",		}, DATA_CPU_MISC_MEMWAIT,	},
	{ { "(-mem_wait)",			"(-mem_wait)",			}, -1,						},

#if 0
	{ { "",						"",						}, -1,						},
	{ { "CMD SING",				"CMD SING",				}, DATA_CPU_MISC_CMDSING,	},
#endif
};


/*--------------------------------------------------------------
 *
 *--------------------------------------------------------------*/

static const char *help_jp[] = {
	"  使用磁盘镜像的应用程序在模拟运行时，如果『子 CPU 驱动』与",
	"『FDC 等待』设置不恰当，应用程序可能无法正常运行。",
	"",
	"『子 CPU 驱动』与『FDC 等待』的组合如下所示。",
	"",
	"           设置  |  子 CPU 驱动  | FDC 等待 |  速度  ",
	"          -------+---------------+----------+--------",
	"            (1)  |  0  (-cpu 0)  |    无    |  最快  ",
	"            (2)  |  1  (-cpu 1)  |    无    |  较快  ",
	"            (3)  |  1  (-cpu 1)  |    有    |  较慢  ",
	"            (4)  |  2  (-cpu 2)  |    无    |  很慢  ",
	"            (5)  |  2  (-cpu 2)  |    有    |  最稳  ",
	"",
	"  设置(1)：速度最快，大多数应用程序都能运行，默认使用此设置。",
	"  设置(2)：速度较快，部分应用程序只有在此设置下才能运行。",
	"  设置(3)：速度较慢，极少数应用程序需要此设置。",
	"  设置(4)(5)：速度最慢，通常不需要使用；它们兼容性最好。",
	"",
	"  如果设置(1)无法运行应用程序，请依次尝试设置(2)、(3)等。",
	"  另外，如果访问磁盘时速度下降或声音中断，更改这些设置也可能",
	"  改善问题。",
	0,
};

static const char *help_en[] = {
	" I'm waiting for translator... ",
	0,
};

#endif /* MENU_CPU_MESSAGE_H_INCLUDED */
