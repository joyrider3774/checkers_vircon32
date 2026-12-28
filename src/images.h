// made by tools/make_assets.py from the Playdate version's colour graphics, scaled 1.5 times: do not edit
#ifndef IMAGES_H
#define IMAGES_H

#define TEXTURE_COUNT 4
#define IMAGE_COUNT 109

#define IMG_TITLESCREEN 0
#define IMG_CREDITS 1
#define IMG_PANEL 2
#define IMG_BLACK 3
#define IMG_WHITE 4
#define IMG_BLUE 5
#define IMG_RED 6
#define IMG_BLUEKING 7
#define IMG_REDKING 8
#define IMG_SELECT 9
#define IMG_SELECT_MOVE 10
#define IMG_PLAYER 11
#define IMG_CPU 12
#define IMG_PLAYERWINS 13
#define IMG_CPUWINS 14
#define IMG_DRAW 15
#define IMG_CONFIRMQUIT 16
#define IMG_PLAY1 17
#define IMG_PLAY2 18
#define IMG_OPTIONS1 19
#define IMG_OPTIONS2 20
#define IMG_CREDITS1 21
#define IMG_CREDITS2 22
#define IMG_VERYEASY1 23
#define IMG_VERYEASY2 24
#define IMG_EASY1 25
#define IMG_EASY2 26
#define IMG_HARD1 27
#define IMG_HARD2 28
#define IMG_VERYHARD1 29
#define IMG_VERYHARD2 30
#define IMG_JUMPENABLED1 31
#define IMG_JUMPENABLED2 32
#define IMG_JUMPDISABLED1 33
#define IMG_JUMPDISABLED2 34
#define IMG_MUSICENABLED1 35
#define IMG_MUSICENABLED2 36
#define IMG_MUSICDISABLED1 37
#define IMG_MUSICDISABLED2 38
#define IMG_SOUNDENABLED1 39
#define IMG_SOUNDENABLED2 40
#define IMG_SOUNDDISABLED1 41
#define IMG_SOUNDDISABLED2 42
#define IMG_BOARDCLASSIC1 43
#define IMG_BOARDCLASSIC2 44
#define IMG_BOARD3D1 45
#define IMG_BOARD3D2 46
#define IMG_MENUPLAY1 47
#define IMG_MENUPLAY2 48
#define IMG_MENUOPTIONS1 49
#define IMG_MENUOPTIONS2 50
#define IMG_MENURULES1 51
#define IMG_MENURULES2 52
#define IMG_MENUCREDITS1 53
#define IMG_MENUCREDITS2 54
#define IMG_RULESBACKGROUND 55
#define IMG_RULESMOVING 56
#define IMG_RULESTAKING 57
#define IMG_RULESWINNING 58
#define IMG_RULESBUTTONS 59
#define IMG_RULESLEFT 60
#define IMG_RULESRIGHT 61
#define IMG_VARIANTENGLISH 62
#define IMG_VARIANTRUSSIAN 63
#define IMG_VARIANTBRAZILIAN 64
#define IMG_VARIANTPOOL 65
#define IMG_VARIANTSPANISH 66
#define IMG_VARIANTCZECH 67
#define IMG_RULESENGLISH1 68
#define IMG_RULESENGLISH2 69
#define IMG_RULESRUSSIAN1 70
#define IMG_RULESRUSSIAN2 71
#define IMG_RULESBRAZILIAN1 72
#define IMG_RULESBRAZILIAN2 73
#define IMG_RULESPOOL1 74
#define IMG_RULESPOOL2 75
#define IMG_RULESSPANISH1 76
#define IMG_RULESSPANISH2 77
#define IMG_RULESCZECH1 78
#define IMG_RULESCZECH2 79
#define IMG_VARIANTTHAI 80
#define IMG_RULESTHAI1 81
#define IMG_RULESTHAI2 82
#define IMG_VARIANTGERMAN 83
#define IMG_RULESGERMAN1 84
#define IMG_RULESGERMAN2 85
#define IMG_GIVEAWAYON1 86
#define IMG_GIVEAWAYON2 87
#define IMG_GIVEAWAYOFF1 88
#define IMG_GIVEAWAYOFF2 89
#define IMG_SIDEBARLEFT 90
#define IMG_SIDEBARRIGHT 91
#define IMG_BOARD3D 92
#define IMG_TOKENRED0 93
#define IMG_TOKENRED1 94
#define IMG_TOKENRED2 95
#define IMG_TOKENRED3 96
#define IMG_TOKENRED4 97
#define IMG_TOKENRED5 98
#define IMG_TOKENRED6 99
#define IMG_TOKENRED7 100
#define IMG_TOKENCREAM0 101
#define IMG_TOKENCREAM1 102
#define IMG_TOKENCREAM2 103
#define IMG_TOKENCREAM3 104
#define IMG_TOKENCREAM4 105
#define IMG_TOKENCREAM5 106
#define IMG_TOKENCREAM6 107
#define IMG_TOKENCREAM7 108

//texture, left, top, width and height of every picture, in the order of the IMG_ numbers
int[IMAGE_COUNT][5] imageRects = {
	{0, 0, 361, 600, 360},
	{1, 0, 0, 600, 360},
	{0, 641, 0, 120, 360},
	{2, 929, 176, 45, 45},
	{2, 975, 176, 45, 45},
	{2, 924, 264, 45, 45},
	{2, 970, 264, 45, 45},
	{2, 975, 440, 45, 45},
	{2, 975, 528, 45, 45},
	{2, 975, 616, 45, 45},
	{2, 975, 704, 45, 45},
	{2, 912, 352, 104, 50},
	{2, 0, 968, 104, 50},
	{0, 601, 361, 350, 128},
	{0, 0, 722, 350, 128},
	{0, 351, 722, 350, 128},
	{0, 0, 851, 350, 128},
	{2, 794, 440, 180, 68},
	{2, 794, 528, 180, 68},
	{2, 794, 616, 180, 64},
	{2, 794, 704, 180, 64},
	{2, 794, 792, 180, 63},
	{2, 794, 880, 180, 63},
	{0, 351, 851, 396, 87},
	{1, 601, 0, 396, 87},
	{1, 601, 361, 396, 87},
	{1, 0, 722, 396, 87},
	{1, 397, 722, 396, 87},
	{1, 0, 810, 396, 87},
	{1, 397, 810, 396, 87},
	{1, 0, 898, 396, 87},
	{1, 397, 898, 396, 87},
	{2, 0, 0, 396, 87},
	{2, 397, 0, 396, 87},
	{2, 0, 88, 396, 87},
	{2, 397, 88, 396, 87},
	{2, 0, 176, 396, 87},
	{2, 397, 176, 396, 87},
	{2, 0, 264, 396, 87},
	{2, 397, 264, 396, 87},
	{2, 0, 352, 396, 87},
	{2, 397, 352, 396, 87},
	{2, 0, 440, 396, 87},
	{2, 397, 440, 396, 87},
	{2, 0, 528, 396, 87},
	{2, 397, 528, 396, 87},
	{2, 0, 616, 396, 87},
	{0, 924, 0, 88, 84},
	{1, 794, 810, 88, 84},
	{0, 702, 722, 134, 84},
	{0, 837, 722, 134, 84},
	{1, 794, 722, 110, 84},
	{1, 905, 722, 110, 84},
	{0, 748, 851, 118, 84},
	{0, 867, 851, 118, 84},
	{1, 0, 361, 600, 360},
	{2, 794, 176, 134, 80},
	{2, 794, 352, 117, 80},
	{1, 883, 810, 138, 80},
	{2, 794, 264, 129, 80},
	{0, 952, 361, 36, 80},
	{0, 972, 722, 36, 80},
	{3, 269, 616, 258, 80},
	{3, 684, 528, 270, 80},
	{3, 397, 528, 286, 80},
	{2, 794, 88, 204, 80},
	{3, 0, 616, 268, 80},
	{1, 794, 898, 228, 80},
	{2, 397, 616, 396, 87},
	{2, 0, 704, 396, 87},
	{2, 397, 704, 396, 87},
	{2, 0, 792, 396, 87},
	{2, 397, 792, 396, 87},
	{2, 0, 880, 396, 87},
	{2, 397, 880, 396, 87},
	{3, 0, 0, 396, 87},
	{3, 397, 0, 396, 87},
	{3, 0, 88, 396, 87},
	{3, 397, 88, 396, 87},
	{3, 0, 176, 396, 87},
	{2, 794, 0, 216, 80},
	{3, 397, 176, 396, 87},
	{3, 0, 264, 396, 87},
	{3, 528, 616, 256, 80},
	{3, 397, 264, 396, 87},
	{3, 0, 352, 396, 87},
	{3, 397, 352, 396, 87},
	{3, 0, 440, 396, 87},
	{3, 397, 440, 396, 87},
	{3, 0, 528, 396, 87},
	{0, 762, 0, 80, 360},
	{0, 843, 0, 80, 360},
	{0, 0, 0, 640, 360},
	{0, 490, 980, 30, 18},
	{0, 424, 980, 32, 18},
	{0, 989, 361, 34, 21},
	{0, 986, 851, 36, 23},
	{0, 274, 980, 38, 26},
	{0, 188, 980, 42, 28},
	{0, 98, 980, 44, 33},
	{0, 0, 980, 48, 36},
	{0, 521, 980, 30, 18},
	{0, 457, 980, 32, 18},
	{0, 389, 980, 34, 21},
	{0, 352, 980, 36, 23},
	{0, 313, 980, 38, 26},
	{0, 231, 980, 42, 28},
	{0, 143, 980, 44, 33},
	{0, 49, 980, 48, 36}
};

#endif
