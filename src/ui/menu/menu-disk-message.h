#ifndef MENU_DISK_MESSAGE_H_INCLUDED
#define MENU_DISK_MESSAGE_H_INCLUDED

/*--------------------------------------------------------------
 * 「ディスク」 タブ
 *--------------------------------------------------------------*/
static const t_menulabel data_disk_image_drive[] = {
	{ { " <<< DRIVE [1:] >>> ",	"<<< 驱动器 [1:] >>> ",	}, },
	{ { " <<< DRIVE [2:] >>> ",	"<<< 驱动器 [2:] >>> ",	}, },
};
static const t_menulabel data_disk_info_drive[] = {
	{ { "   DRIVE [1:]   ",		" 驱动器 [1:]   ",		}, },
	{ { "   DRIVE [2:]   ",		" 驱动器 [2:]   ",		}, },
};

enum {
	DATA_DISK_IMAGE_EMPTY,
	DATA_DISK_IMAGE_BLANK
};
static const t_menulabel data_disk_image[] = {
	{ { "< EMPTY >                 ",	"< 空 >                    ",	}, },
	{ { "  Create Blank  ",				" 创建空白磁盘 ",				}, },
};

enum {
	DATA_DISK_INFO_STAT,		/* "STATUS     READY" で16文字 */
	DATA_DISK_INFO_STAT_READY,
	DATA_DISK_INFO_STAT_BUSY,
	DATA_DISK_INFO_ATTR,		/* "ATTR  READ/WRITE" で16文字 */
	DATA_DISK_INFO_ATTR_RW,
	DATA_DISK_INFO_ATTR_RO,
	DATA_DISK_INFO_NR,			/* "IMAGE  xxxxxxxxx" で16文字、 x は 9文字 */
	DATA_DISK_INFO_NR_BROKEN,
	DATA_DISK_INFO_NR_OVER
};
static const t_menulabel data_disk_info[] = {
	{ { "STATUS     ",		"状态       ",		} },
	{ {            "READY",	           "就绪",	} },
	{ {            "BUSY ",	           "忙碌 ",	} },
	{ { "ATTR  ",			"属性  ",			} },
	{ {       "  Writable",	      "    可写入",	} },
	{ {       " Read Only",	      "  只读    ",	} },
	{ { "IMAGE  ",			"总数   ",			} },
	{ {          "+BROKEN",	          " +损坏",	} },
	{ {            " OVER",	          " 以上 ",	} },
};



enum {
	IMG_OPEN,
	IMG_CLOSE,
	IMG_BOTH,
	IMG_COPY,
	IMG_ATTR
};
static const t_menulabel data_disk_button_drv1[] = {
	{ { " DRIVE [1:]           OPEN ",	" 驱动器 [1:]        装入 ",	}, },
	{ { " DRIVE [1:]          CLOSE ",	" 驱动器 [1:]        弹出 ",	}, },
	{ { " DRIVE [1:][2:] BOTH  OPEN ",	" 驱动器 [1:][2:] 同时装入 ",	}, },
	{ { " DRIVE [1:] <= [2:]   OPEN ",	" 驱动器 [1:] <- [2:] 装入 ",	}, },
	{ { " CHANGE ATTRIBUTE of IMAGE ",	" 更改镜像属性 ",	}, },
};
static const t_menulabel data_disk_button_drv2[] = {
	{ { " DRIVE [2:]           OPEN ",	" 驱动器 [2:]        装入 ",	}, },
	{ { " DRIVE [2:]          CLOSE ",	" 驱动器 [2:]        弹出 ",	}, },
	{ { " DRIVE [1:][2:] BOTH  OPEN ",	" 驱动器 [1:][2:] 同时装入 ",	}, },
	{ { " DRIVE [1:] => [2:]   OPEN ",	" 驱动器 [1:] -> [2:] 装入 ",	}, },
	{ { " CHANGE ATTRIBUTE of IMAGE ",	" 更改镜像属性 ",	}, },
};
static const t_menulabel data_disk_button_drv1swap[] = {
	{ { " OPEN           DRIVE [1:] ",	" 装入       驱动器 [1:] ",	}, },
	{ { " CLOSE          DRIVE [1:] ",	" 弹出       驱动器 [1:] ",	}, },
	{ { " OPEN  BOTH DRIVE [1:][2:] ",	" 同时装入驱动器 [2:][1:] ",	}, },
	{ { " OPEN   DRIVE [1:] => [2:] ",	" 装入 驱动器 [2:] -> [1:] ",	}, },
	{ { " CHANGE ATTRIBUTE of IMAGE ",	" 更改镜像属性 ",	}, },
};
static const t_menulabel data_disk_button_drv2swap[] = {
	{ { " OPEN           DRIVE [2:] ",	" 装入       驱动器 [2:] ",	}, },
	{ { " CLOSE          DRIVE [2:] ",	" 弹出       驱动器 [2:] ",	}, },
	{ { " OPEN  BOTH DRIVE [1:][2:] ",	" 同时装入驱动器 [2:][1:] ",	}, },
	{ { " OPEN   DRIVE [1:] <= [2:] ",	" 装入 驱动器 [2:] <- [1:] ",	}, },
	{ { " CHANGE ATTRIBUTE of IMAGE ",	" 更改镜像属性 ",	}, },
};



enum {
	DATA_DISK_OPEN_OPEN,
	DATA_DISK_OPEN_BOTH
};
static const t_menulabel data_disk_open_drv1[] = {
	{ { " OPEN FILE in DRIVE [1:] ",		" 将镜像文件装入驱动器 [1:] ",			}, },
	{ { " OPEN FILE in DRIVE [1:] & [2:] ",	" 将镜像文件装入驱动器 [1:] 和 [2:] ",	}, },
};
static const t_menulabel data_disk_open_drv2[] = {
	{ { " OPEN FILE in DRIVE [2:] ",		" 将镜像文件装入驱动器 [2:] ",			}, },
	{ { " OPEN FILE in DRIVE [1:] & [2:] ",	" 将镜像文件装入驱动器 [1:] 和 [2:] ",	}, },
};



enum {
	DATA_DISK_ATTR_TITLE1,
	DATA_DISK_ATTR_TITLE1_,
	DATA_DISK_ATTR_TITLE2,
	DATA_DISK_ATTR_RENAME,
	DATA_DISK_ATTR_PROTECT,
	DATA_DISK_ATTR_FORMAT,
	DATA_DISK_ATTR_BLANK,
	DATA_DISK_ATTR_CANCEL
};
static const t_menulabel data_disk_attr[] = {
	{ { " Change Attribute of the image at drive 1: ",	" 驱动器 1: 的镜像 ",		}, },
	{ { " Change Attribute of the image at drive 2: ",	" 驱动器 2: 的镜像 ",		}, },
	{ { " ",											" 更改属性等操作 ",	}, },
	{ { "RENAME",										"重命名",						}, },
	{ { "PROTECT",										"更改属性",						}, },
	{ { "(UN)FORMAT",									"(取消)格式化",			}, },
	{ { "APPEND BLANK",									"追加空白镜像",				}, },
	{ { "CANCEL",										" 取消 ",						}, },
};

enum {
	DATA_DISK_ATTR_RENAME_TITLE1,
	DATA_DISK_ATTR_RENAME_TITLE1_,
	DATA_DISK_ATTR_RENAME_TITLE2,
	DATA_DISK_ATTR_RENAME_OK,
	DATA_DISK_ATTR_RENAME_CANCEL
};
static const t_menulabel data_disk_attr_rename[] = {
	{ { " Rename the image at drive 1: ",	" 驱动器 1: 的镜像 ",	}, },
	{ { " Rename the image at drive 2: ",	" 驱动器 2: 的镜像 ",	}, },
	{ { " ",								" 重命名 ",	}, },
	{ { "  OK  ",							" 更改 ",					}, },
	{ { "CANCEL",							" 取消 ",					}, },
};

enum {
	DATA_DISK_ATTR_PROTECT_TITLE1,
	DATA_DISK_ATTR_PROTECT_TITLE1_,
	DATA_DISK_ATTR_PROTECT_TITLE2,
	DATA_DISK_ATTR_PROTECT_SET,
	DATA_DISK_ATTR_PROTECT_UNSET,
	DATA_DISK_ATTR_PROTECT_CANCEL
};
static const t_menulabel data_disk_attr_protect[] = {
	{ { " (Un)Peotect the image at drive 1: ",	" 驱动器 1: 的镜像 ",			}, },
	{ { " (Un)Peotect the image at drive 2: ",	" 驱动器 2: 的镜像 ",			}, },
	{ { " ",									" 更改写保护状态 ",	}, },
	{ { " SET PROTECT ",						" 设置写保护 ",			}, },
	{ { " UNSET PROTECT ",						" 解除写保护 ",			}, },
	{ { " CANCEL ",								" 取消 ",							}, },
};

enum {
	DATA_DISK_ATTR_FORMAT_TITLE1,
	DATA_DISK_ATTR_FORMAT_TITLE1_,
	DATA_DISK_ATTR_FORMAT_TITLE2,
	DATA_DISK_ATTR_FORMAT_WARNING,
	DATA_DISK_ATTR_FORMAT_DO,
	DATA_DISK_ATTR_FORMAT_NOT,
	DATA_DISK_ATTR_FORMAT_CANCEL
};
static const t_menulabel data_disk_attr_format[] = {
	{ { " (Un)Format the image at drive 1: ",		" 驱动器 1: 的镜像 ",						}, },
	{ { " (Un)Format the image at drive 2: ",		" 驱动器 2: 的镜像 ",						}, },
	{ { " ",										" （取消）格式化 ",				}, },
	{ { "[WARNING : data in the image will lost!]",	"[注意：镜像内的数据将被清除！]",	}, },
	{ { " FORMAT ",									" 格式化 ",							}, },
	{ { " UNFORMAT ",								" 取消格式化 ",						}, },
	{ { " CANCEL ",									" 取消 ",										}, },
};

enum {
	DATA_DISK_ATTR_BLANK_TITLE1,
	DATA_DISK_ATTR_BLANK_TITLE1_,
	DATA_DISK_ATTR_BLANK_TITLE2,
	DATA_DISK_ATTR_BLANK_OK,
	DATA_DISK_ATTR_BLANK_CANCEL,
	DATA_DISK_ATTR_BLANK_END
};
static const t_menulabel data_disk_attr_blank[] = {
	{ { " Append Blank image at drive 1: ",	" 向驱动器 1: 的文件 ",		}, },
	{ { " Append Blank image at drive 2: ",	" 向驱动器 2: 的文件 ",		}, },
	{ { " ",								" 追加空白镜像 ",	}, },
	{ { " APPEND ",							" 追加空白镜像 ",			}, },
	{ { " CANCEL ",							" 取消 ",							}, },
};



enum {
	DATA_DISK_BLANK_FSEL,
	DATA_DISK_BLANK_WARN_0,
	DATA_DISK_BLANK_WARN_1,
	DATA_DISK_BLANK_WARN_APPEND,
	DATA_DISK_BLANK_WARN_CANCEL
};
static const t_menulabel data_disk_blank[] = {
	{ { " Create a new file as blank image file.",	" 新建空白镜像文件 ",	}, },
	{ { " This File Already Exist. ",				" 指定的文件已经存在。 ",		}, },
	{ { " Append a blank image ? ",					" 要追加空白镜像吗？ ",			}, },
	{ { " APPEND ",									" 追加 ",									}, },
	{ { " CANCEL ",									" 取消 ",										}, },
};


enum {
	DATA_DISK_FNAME,
	DATA_DISK_FNAME_TITLE,
	DATA_DISK_FNAME_LINE,
	DATA_DISK_FNAME_SAME,
	DATA_DISK_FNAME_SEP,
	DATA_DISK_FNAME_RO,
	DATA_DISK_FNAME_RO_1,
	DATA_DISK_FNAME_RO_2,
	DATA_DISK_FNAME_RO_X,
	DATA_DISK_FNAME_RO_Y,
	DATA_DISK_FNAME_OK
};
static const t_menulabel data_disk_fname[] = {
	{ { " Show Filename  ",									" 确认文件名 ",									}, },
	{ { " Disk Image Filename ",							" 确认磁盘镜像文件名 ",					}, },
	{ { "------------------------------------------------",	"------------------------------------------------",	}, },
	{ { " Same file Drive 1: as Drive 2 ",					" 驱动器 1: 和 2: 使用同一文件 ",			}, },
	{ { " ",												" ",												}, },
	{ { "    * The disk image file(s) is read-only.      ",	"* 存在只读磁盘镜像文件。",	}, },
	{ { "      All images in this file are regarded      ",	"  此文件包含的所有镜像都会",	}, },
	{ { "      as WRITE-PROTECTED.                       ",	"  按写保护状态处理。",	}, },
	{ { "      Writing to the image is ignored, but      ",	"  对此文件的写入都会被忽略，",	}, },
	{ { "      not error depending on situation.         ",	"  但可能不会报告错误。",	}, },
	{ { "  OK  ",											" 确认 ",											}, },
};



enum {
	DATA_DISK_DISPSWAP,
	DATA_DISK_DISPSWAP_INFO_1,
	DATA_DISK_DISPSWAP_INFO_2,
	DATA_DISK_DISPSWAP_OK
};
static const t_menulabel data_disk_dispswap[] = {
	{ { "Swap Drv-Disp",					"反转驱动器顺序",										}, },
	{ { "Swap Drive-Display placement",		"交换驱动器 [1:] 和 [2:] 的左右显示位置",	}, },
	{ { "This setting effects next time. ",	"此设置从下次进入菜单模式起生效 ",	}, },
	{ { "  OK  ",							" 确认 ",												}, },
};



enum {
	DATA_DISK_DISPSTATUS
};
static const t_menulabel data_disk_dispstatus[] = {
	{ { "Show Imagename",					"显示镜像名",										}, },
};

#endif /* MENU_DISK_MESSAGE_H_INCLUDED */
