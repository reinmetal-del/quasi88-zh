#ifndef MENU_VOLUME_MESSAGE_H_INCLUDED
#define MENU_VOLUME_MESSAGE_H_INCLUDED

/*--------------------------------------------------------------
 * 「音量」 タブ
 *--------------------------------------------------------------*/
enum {
	DATA_VOLUME_TOTAL,
	DATA_VOLUME_LEVEL,
	DATA_VOLUME_DEPEND,
	DATA_VOLUME_AUDIO,
	DATA_VOLUME_AUDIO_SET,
	DATA_VOLUME_AUDIO_QUIT,
	DATA_VOLUME_AUDIO_INFO,
};
static const t_menulabel data_volume[] = {
	{ { " Volume ",				" 音量 ",						}, },
	{ { " Level ",				" 级别 ",						}, },
	{ { " depend on FM-level ",	" 以下项目依赖 FM 音量 ",	}, },

	{ { " Setting ",												" 详细设置 ",											}, },
	{ { " <<< Sound-device Setting >>> ",							" <<< 声音设备详细设置 >>> ",					}, },
	{ { " EXIT ",													" 返回 ",												}, },
	{ { " The settings are applied in the return from the menu. ",	" 返回菜单模式时将应用设置。",	}, },
};



static const t_menulabel data_volume_no[] = {
	{ { " SoundBoard (OPN)                        [ Sound Output is not available. ] ",	" 声卡 (OPN)                [ 未编入声音输出 ] ",	}, },
	{ { " SoundBoard II (OPNA)                    [ Sound Output is not available. ] ",	" 声卡 II (OPNA)             [ 未编入声音输出 ] ",	}, },
	{ { " SoundBoard (OPN)                   [ Sound Output is OFF. ] ",				" 声卡 (OPN)       [ 声音输出已关闭 ] ",					}, },
	{ { " SoundBoard II (OPNA)               [ Sound Output is OFF. ] ",				" 声卡 II (OPNA)    [ 声音输出已关闭 ] ",					}, },
};



static const t_menulabel data_volume_type[] = {
	{ { " SoundBoard (OPN)            [ MAME built-in FM Generator ] ",	" 声卡 (OPN)      [ FM 音源：内置 MAME ] ",	}, },
	{ { " SoundBoard II (OPNA)        [ MAME built-in FM-Generator ] ",	" 声卡 II (OPNA)   [ FM 音源：内置 MAME ] ",	}, },
	{ { " SoundBoard (OPN)                    [ fmgen FM-Generator ] ",	" 声卡 (OPN)         [ FM 音源：fmgen ] ",	}, },
	{ { " SoundBoard II (OPNA)                [ fmgen FM-Generator ] ",	" 声卡 II (OPNA)      [ FM 音源：fmgen ] ",	}, },
};






enum {
	VOL_TOTAL,
	VOL_FM,
	VOL_PSG,
	VOL_BEEP,
	VOL_PCG,
	VOL_RHYTHM,
	VOL_ADPCM,
	VOL_FMGEN,
	VOL_SAMPLE
};

static const t_volume data_volume_total[] = {
	{ { " VOLUME [db]    :",	" 音量 [dB]    ：",	}, VOL_TOTAL,	VOL_MIN,		VOL_MAX,		1,	4,	},
};

static const t_volume data_volume_level[] = {
	{ { " FM sound   [%] :",	" FM 音量     [%]：",	}, VOL_FM,		FMVOL_MIN,		FMVOL_MAX,		1,	10,	},
	{ { " PSG sound  [%] :",	" PSG 音量    [%]：",	}, VOL_PSG,		PSGVOL_MIN,		PSGVOL_MAX,		1,	10,	},
};

static const t_volume data_volume_rhythm[] = {
	{ { " RHYTHM     [%] :",	" 节奏音量    [%]：",	}, VOL_RHYTHM,	RHYTHMVOL_MIN,	RHYTHMVOL_MAX,	1,	10,	},
	{ { " ADPCM      [%] :",	" ADPCM 音量  [%]：",	}, VOL_ADPCM,	ADPCMVOL_MIN,	ADPCMVOL_MAX,	1,	10,	},
};

static const t_volume data_volume_fmgen[] = {
	{ { " FM & PSG   [%] :",	" FM/PSG 音量 [%]：",	}, VOL_FMGEN,	FMGENVOL_MIN,	FMGENVOL_MAX,	1,	10,	},
};

static const t_volume data_volume_misc[] = {
	{ { " BEEP sound [%] :",	" BEEP 音     [%]：",	}, VOL_BEEP,	BEEPVOL_MIN,	BEEPVOL_MAX,	1,	10,	},
	{ { " PCG sound  [%] :",	" PCG-8100 音 [%]：",	}, VOL_PCG,		PCGVOL_MIN,		PCGVOL_MAX,		1,	10,	},
};

static const t_volume data_volume_sample[] = {
	{ { " SAMPLE snd [%] :",	" 采样音      [%]：",	}, VOL_SAMPLE,	SAMPLEVOL_MIN,	SAMPLEVOL_MAX,	1,	10,	},
};


enum {
	DATA_VOLUME_AUDIO_FMGEN,
	DATA_VOLUME_AUDIO_FREQ,
	DATA_VOLUME_AUDIO_SAMPLE,
};
static const t_menulabel data_volume_audio[] = {
	{ { " FM Generator     ",								" FM 音源生成器            ",						}, },
	{ { " Sample-Frequency ([Hz], Range = 8000-48000) ",	" 采样频率 ([Hz],范围＝8000 - 48000) ",	}, },
	{ { " Sample Data      ",								" 是否使用采样音           ",						}, },
};

static const t_menudata data_volume_audio_fmgen[] = {
	{ { " MAME built-in ",	" 内置 MAME  ",	}, FALSE,	},
	{ { " fmgen",			" fmgen",		}, TRUE,	},
};
static const t_menudata data_volume_audio_freq_combo[] = {
	{ { "48000",	"48000",	}, 48000,	},
	{ { "44100",	"44100",	}, 44100,	},
	{ { "22050",	"22050",	}, 22050,	},
	{ { "11025",	"11025",	}, 11025,	},
};
static const t_menudata data_volume_audio_sample[] = {
	{ { " Not Use       ",	" 不使用 ",	}, FALSE,	},
	{ { " Use",				" 使用 ",	}, TRUE,	},
};


static const t_menulabel data_volume_audiodevice_stop[] = {
	{ { " (The sound device is stopping.)",	" （声音设备已停止）",	}, },
};


#endif /* MENU_VOLUME_MESSAGE_H_INCLUDED */
