#ifndef MENU_TAPE_MESSAGE_H_INCLUDED
#define MENU_TAPE_MESSAGE_H_INCLUDED

/*--------------------------------------------------------------
 * 「テープ」 タブ
 *--------------------------------------------------------------*/
enum {
	DATA_TAPE_IMAGE,
	DATA_TAPE_INTR
};
static const t_menulabel data_tape[] = {
	{ { " Tape image ",			" 磁带镜像 ",			}, },
	{ { " Tape Load Timing ",	" 磁带读取处理方式 ",	}, },
};



enum {
	DATA_TAPE_FOR,
	DATA_TAPE_CHANGE,
	DATA_TAPE_EJECT,
	DATA_TAPE_FSEL,
	DATA_TAPE_REWIND,
	DATA_TAPE_WARN_0,
	DATA_TAPE_WARN_1,
	DATA_TAPE_WARN_APPEND,
	DATA_TAPE_WARN_CANCEL
};
static const t_menulabel data_tape_load[] = {
	{ { " for Load :",												" 读取用：",										}, },
	{ { " Change File ",											" 更改文件 ",									}, },
	{ { " Eject  ",													" 弹出 ",											}, },
	{ { " Input (Select) a tape-load-image filename. (CMT/T88)",	"请输入读取用磁带镜像(CMT/T88)",	}, },
	{ { " Rewind ",													" 倒带 ",											}, },
};
static const t_menulabel data_tape_save[] = {
	{ { " for Save :",												" 保存用：",										}, },
	{ { " Change File ",											" 更改文件 ",									}, },
	{ { " Eject  ",													" 弹出 ",											}, },
	{ { " Input (Select) a tape-save-image filename. (CMT)",		"请输入保存用磁带镜像(CMT)",		}, },
	{ { NULL,														NULL,												}, },
	{ { " This File Already Exist. ",								" 指定的文件已经存在。 ",			}, },
	{ { " Append a tape image ? ",									" 要向磁带镜像追加内容吗？ ",			}, },
	{ { " OK ",														" 追加 ",										}, },
	{ { " CANCEL ",													" 取消 ",											}, },
};


static const t_menudata data_tape_intr[] = {
	{ { " Use Interrupt     (Choose in N88-BASIC mode) ",					" 使用中断     (N88-BASIC 必须选择此项) ",	}, TRUE,	},
	{ { " Not Use Interrupt (Choose in N-BASIC mode for LOAD speed-up) ",	" 不使用中断 (N-BASIC 也可使用，读取更快) ", }, FALSE,	},
};

#endif /* MENU_TAPE_MESSAGE_H_INCLUDED */
