#ifndef MENU_MOUSE_MESSAGE_H_INCLUDED
#define MENU_MOUSE_MESSAGE_H_INCLUDED

/*--------------------------------------------------------------
 * 「マウス」 タブ
 *--------------------------------------------------------------*/
enum {
	DATA_MOUSE_MODE,
	DATA_MOUSE_SERIAL,

	DATA_MOUSE_SYSTEM,

	DATA_MOUSE_DEVICE_MOUSE,
	DATA_MOUSE_DEVICE_JOY,
	DATA_MOUSE_DEVICE_JOY2,
	DATA_MOUSE_DEVICE_ABOUT,

	DATA_MOUSE_DEVICE_NUM,

	DATA_MOUSE_CONNECTING,
	DATA_MOUSE_SWAP_MOUSE,
	DATA_MOUSE_SWAP_JOY,
	DATA_MOUSE_SWAP_JOY2
};
static const t_menulabel data_mouse[] = {
	{ { " Mouse / Joystick setting ",			" 鼠标/摇杆连接 ",	}, },
	{ { " Serial-mouse ",						" 串口鼠标 ",					}, },

	{ { " [ System Setup  (Some settings are disabled in some systems.)]               ",	" 【系统设置  (部分设置会因系统而不起作用)】                 ",	}, },

	{ { " Mouse ",								" 鼠标输入 ",						}, },
	{ { " Joystick ",							" 摇杆输入 ",			}, },
	{ { " Joystick(2) ",						" 摇杆(2)输入 ",		}, },
	{ { " About ",								" ※ ",								}, },

	{ { " %d Joystick(s) is found.",			"  可使用 %d 个摇杆。",	}, },

	{ { "  Connecting mouse-port   ",			"  已连接到鼠标端口        ",					}, },
	{ { "Swap mouse buttons",					"交换左右按键",						}, },
	{ { "Swap joystick buttons (-joy_swap)",	"交换 AB 按键 (-joyswap)",			}, },
	{ { "Swap joystick buttons",				"交换 AB 按键",						}, },
};



static const t_menudata data_mouse_mode[] = {
	{ { "Not Connect               (-nomouse) ",	"不连接任何设备                       (-nomouse) ",	}, MOUSE_NONE,		},
	{ { "Connect Mouse             (-mouse)   ",	"连接鼠标                             (-mouse)   ",	}, MOUSE_MOUSE,		},
	{ { "Connect Mouse as joystick (-joymouse)",	"以摇杆模式连接鼠标                   (-joymouse)",	}, MOUSE_JOYMOUSE,	},
	{ { "Connect joystick          (-joystick)",	"连接摇杆                             (-joystick)",	}, MOUSE_JOYSTICK,	},
};



static const t_menulabel data_mouse_serial[] = {
	{ { "Connect (-serialmouse)",	"连接 (-serialmouse)",	}, },
};



static const t_menudata data_mouse_mouse_key_mode[] = {
	{ { " Not Assigned ",			" 不映射按键",		},  0,	},
	{ { " Assign to 2,4,6,8,x,z ",	" 映射为 2,4,6,8,x,z    ",	},  1,	},
	{ { " Assign arbitrarily    ",	" 指定任意按键        ",	},  2,	},
};
static const t_menudata data_mouse_mouse[] = {
	{ { "             ",		"             ",		},   0,	},
	{ { "                \036",	"               ↑",	},  -1,	},
	{ { " ",					" ",					},   2,	},
	{ { "\035           \034 ",	"←        → ",		},   3,	},
	{ { "                \037",	"               ↓",	},  -1,	},
	{ { "             ",		"             ",		},   1,	},
	{ { "",						"",						},  -1,	},
	{ { " L ",					" 左 ",					},   4,	},
	{ { "",						"",						},  -1,	},
	{ { " R ",					" 右 ",					},   5, },
};



static const t_menudata data_mouse_joy_key_mode[] = {
	{ { " Not Assigned ",			" 不映射按键",		},  0,	},
	{ { " Assign to 2,4,6,8,x,z ",	" 映射为 2,4,6,8,x,z    ",	},  1,	},
	{ { " Assign arbitrarily    ",	" 指定任意按键        ",	},  2,	},
};
static const t_menudata data_mouse_joy[] = {
	{ { "             ",			"             ",		},   0,	},
	{ { "                \036",		"               ↑",	},  -1,	},
	{ { " ",						" ",					},   2,	},
	{ { "\035           \034 ",		"←        → ",		},   3,	},
	{ { "                \037",		"               ↓",	},  -1,	},
	{ { "             ",			"             ",		},   1,	},
	{ { " A ",						" Ａ ",					},   4,	},
	{ { " B ",						" Ｂ ",					},   5,	},
	{ { " C ",						" Ｃ ",					},   6,	},
	{ { " D ",						" Ｄ ",					},   7,	},
	{ { " E ",						" Ｅ ",					},   8,	},
	{ { " F ",						" Ｆ ",					},   9,	},
	{ { " G ",						" Ｇ ",					},  10,	},
	{ { " H ",						" Ｈ ",					},  11,	},
};
static const t_menudata data_mouse_joy2_key_mode[] = {
	{ { " Not Assigned ",			" 不映射按键",		},  0,	},
	{ { " Assign to 2,4,6,8,x,z ",	" 映射为 2,4,6,8,x,z    ",	},  1,	},
	{ { " Assign arbitrarily    ",	" 指定任意按键        ",	},  2,	},
};
static const t_menudata data_mouse_joy2[] = {
	{ { "             ",			"             ",		},   0,	},
	{ { "                \036",		"               ↑",	},  -1,	},
	{ { " ",						" ",					},   2,	},
	{ { "\035           \034 ",		"←        → ",		},   3,	},
	{ { "                \037",		"               ↓",	},  -1,	},
	{ { "             ",			"             ",		},   1,	},
	{ { " A ",						" Ａ ",					},   4,	},
	{ { " B ",						" Ｂ ",					},   5,	},
	{ { " C ",						" Ｃ ",					},   6,	},
	{ { " D ",						" Ｄ ",					},   7,	},
	{ { " E ",						" Ｅ ",					},   8,	},
	{ { " F ",						" Ｆ ",					},   9,	},
	{ { " G ",						" Ｇ ",					},  10,	},
	{ { " H ",						" Ｈ ",					},  11,	},
};



static const t_volume data_mouse_sensitivity[] = {
	{ { " Sensitivity [%] :",	" 鼠标灵敏度 [%]：",	}, -1, 10, 200, 1, 10},
};



static const t_menulabel data_mouse_misc_msg[] = {
	{ { " Mouse Cursor : ",	" 鼠标指针 ",	}, },
};
static const t_menudata data_mouse_misc[] = {
	{ { "Always show the mouse cursor            (-show_mouse) ",	"始终显示                 (-show_mouse) ",	}, SHOW_MOUSE,	},
	{ { "Always Hide the mouse cursor            (-hide_mouse) ",	"始终隐藏                 (-hide_mouse) ",	}, HIDE_MOUSE,	},
	{ { "Auto-hide the mouse cutsor              (-auto_mouse) ",	"自动隐藏                 (-auto_mouse) ",	}, AUTO_MOUSE,	},
	{ { "Confine the mouse cursor on the screend (-grab_mouse) ",	"限制在窗口内(隐藏)       (-grab_mouse) ",	}, -1        ,	},
	{ { "Confine the mouse cursor when mouse clicked           ",	"点击后限制在窗口内       (-auto_grab)  ",	}, -2        ,	},
};



static const t_menudata data_mouse_debug_hide[] = {
	{ { " SHOW ",	" 显示 ",	}, SHOW_MOUSE,		},
	{ { " HIDE ",	" 隐藏 ",	}, HIDE_MOUSE,		},
	{ { " AUTO ",	" 自动 ",	}, AUTO_MOUSE,		},
};
static const t_menudata data_mouse_debug_grab[] = {
	{ { " UNGRAB ",	" 释放 ",	}, UNGRAB_MOUSE,	},
	{ { " GRAB   ",	" 捕获 ",	}, GRAB_MOUSE,		},
	{ { " AUTO   ",	" 自动 ",	}, AUTO_MOUSE,		},
};

#endif /* MENU_MOUSE_MESSAGE_H_INCLUDED */
