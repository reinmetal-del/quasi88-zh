#ifndef MENU_MISC_MESSAGE_H_INCLUDED
#define MENU_MISC_MESSAGE_H_INCLUDED

/*--------------------------------------------------------------
 * 「その他」 タブ
 *--------------------------------------------------------------*/

enum {
	DATA_MISC_SUSPEND,
	DATA_MISC_SNAPSHOT,
	DATA_MISC_WAVEOUT,
};
static const t_menulabel data_misc[] = {
	{ { "State Save     ",	"状态存档 ",	}, },
	{ { "Screen Shot    ",	"截图保存       ",	}, },
	{ { "Sound Record   ",	"声音保存       ",	}, },
};





enum {
	DATA_MISC_SUSPEND_CHANGE,
	DATA_MISC_SUSPEND_SAVE,
	DATA_MISC_SUSPEND_LOAD,
	DATA_MISC_SUSPEND_NUMBER,
	DATA_MISC_SUSPEND_FSEL
};
static const t_menulabel data_misc_suspend[] = {
	{ { " Change ",								" 更改文件 ",						}, },
	{ { " SAVE ",								" 保存 ",								}, },
	{ { " LOAD ",								" 读取 ",								}, },
	{ { "                         number : ",	"                 编号： ",				}, },
	{ { " Input (Select) a state filename. ",	" 请输入状态文件名 ",	}, },
};


static const t_menudata data_misc_suspend_num[] = {
	{ { "(none)",	"(无)",	}, 0,	},
	{ { "0",		"0",		}, '0',	},
	{ { "1",		"1",		}, '1',	},
	{ { "2",		"2",		}, '2',	},
	{ { "3",		"3",		}, '3',	},
	{ { "4",		"4",		}, '4',	},
	{ { "5",		"5",		}, '5',	},
	{ { "6",		"6",		}, '6',	},
	{ { "7",		"7",		}, '7',	},
	{ { "8",		"8",		}, '8',	},
	{ { "9",		"9",		}, '9',	},
};




enum {
	DATA_MISC_SUSPEND_OK,
	DATA_MISC_RESUME_OK,
	DATA_MISC_SUSPEND_LINE,
	DATA_MISC_SUSPEND_INFO,
	DATA_MISC_SUSPEND_AGREE,
	DATA_MISC_SUSPEND_ERR,
	DATA_MISC_RESUME_ERR,
	DATA_MISC_SUSPEND_REALLY,
	DATA_MISC_SUSPEND_OVERWRITE,
	DATA_MISC_SUSPEND_CANCEL,
	DATA_MISC_RESUME_CANTOPEN
};
static const t_menulabel data_misc_suspend_err[] = {
	{ { "State save Finished.",								"状态已保存。",									}, },
	{ { "State load Finished.",								"状态已恢复。",									}, },
	{ { "----------------------------------------------",	"----------------------------------------------",		}, },
	{ { "      ( Following image files are set )       ",	" ( 已设置以下镜像文件 ) ",		}, },
	{ { " OK ",												"确认",													}, },
	{ { "Error / State save failed.",						"错误：状态未保存。",					}, },
	{ { "Error / State load failed. Reset done",			"错误：状态恢复失败，将执行重置。",	}, },
	{ { "State-file already exist, Over write ?",			"文件已存在，要覆盖吗？",			}, },
	{ { " Over Write ",										"覆盖",												}, },
	{ { " Cancel ",											"取消",													}, },
	{ { "State-file not exist or broken.",					"状态文件不存在或已损坏。",				}, },
};



enum {
	DATA_MISC_SNAPSHOT_FORMAT,
	DATA_MISC_SNAPSHOT_CHANGE,
	DATA_MISC_SNAPSHOT_PADDING,
	DATA_MISC_SNAPSHOT_BUTTON,
	DATA_MISC_SNAPSHOT_FSEL,
	DATA_MISC_SNAPSHOT_CMD
};
static const t_menulabel data_misc_snapshot[] = {
	{ { " Format   ",											" 图像格式   ",											}, },
	{ { " Change ",												" 更改基准名 ",										}, },
	{ { "                    ",									"            ",											}, },
	{ { " SAVE ",												" 保存 ",												}, },
	{ { " Input (Select) a screen-snapshot base-filename. ",	" 请输入要保存的文件(基准名) ",		}, },
#ifdef USE_SSS_CMD
	{ { "Exec following Command",								"执行以下命令",								}, },
#endif /* USE_SSS_CMD */
};

static const t_menudata data_misc_snapshot_format[] = {
	{ { " BMP ",	" BMP ",	}, 0,	},
	{ { " PPM ",	" PPM ",	}, 1,	},
	{ { " RAW ",	" RAW ",	}, 2,	},
};



enum {
	DATA_MISC_WAVEOUT_CHANGE,
	DATA_MISC_WAVEOUT_START,
	DATA_MISC_WAVEOUT_STOP,
	DATA_MISC_WAVEOUT_PADDING,
	DATA_MISC_WAVEOUT_FSEL
};
static const t_menulabel data_misc_waveout[] = {
	{ { " Change ",											" 更改基准名 ",									}, },
	{ { " START ",											" 开始 ",											}, },
	{ { " STOP ",											" 停止 ",											}, },
	{ { "                                            ",		"                                       ",			}, },
	{ { " Input (Select) a sound-record base-filename. ",	" 请输入输出文件(基准名) ",	}, },
};



static const t_menulabel data_misc_sync[] = {
	{ { "synchronize filename with disk-image filename",	"让各文件名与磁盘镜像文件名一致",	}, },
};

#endif /* MENU_MISC_MESSAGE_H_INCLUDED */
