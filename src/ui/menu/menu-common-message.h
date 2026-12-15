#ifndef MENU_LOCAL_MESSAGE_H_INCLUDED
#define MENU_LOCAL_MESSAGE_H_INCLUDED

/*--------------------------------------------------------------
 * ファイル操作エラーダイアログ
 *--------------------------------------------------------------*/

static const t_menulabel data_err_drive[] = {
	{ { " OK ",														" 确认 ",														}, },
	{ { "File in DRIVE %d: / can't open the file, or bad format.",	"驱动器 %d：无法打开文件，或文件格式错误。",	}, },
	{ { "File in DRIVE %d: / can't write the file.",				"驱动器 %d：无法写入此文件。",			}, },
	{ { "File in DRIVE %d: / maybe broken.",						"驱动器 %d：文件可能已损坏。",					}, },
	{ { "File in DRIVE %d: / SEEK Error.",							"驱动器 %d：发生定位错误。",					}, },
	{ { "File in DRIVE %d: / WRITE Error.",							"驱动器 %d：发生写入错误。",					}, },
	{ { "File in DRIVE %d: / strings too long.",					"驱动器 %d：输入的文字过长。",						}, },
	{ { "File in DRIVE %d: / UNEXPECTED Error.",					"驱动器 %d：发生意外错误。",					}, },
};
static const t_menulabel data_err_file[] = {
	{ { " OK ",								" 确认 ",											}, },
	{ { "Error / can't open the file.",		"错误：无法打开文件。",					}, },
	{ { "Error / can't write the file.",	"错误：无法写入此文件。",	}, },
	{ { "Error / maybe broken.",			"错误：文件可能已损坏。",			}, },
	{ { "Error / SEEK Error.",				"错误：发生定位错误。",				}, },
	{ { "Error / WRITE Error.",				"错误：发生写入错误。",			}, },
	{ { "Error / strings too long.",		"错误：输入的文字过长。",					}, },
	{ { "Error / UNEXPECTED Error.",		"错误：发生意外错误。",			}, },
};

#endif /* MENU_LOCAL_MESSAGE_H_INCLUDED */
