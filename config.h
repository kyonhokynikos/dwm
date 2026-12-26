/* See LICENSE file for copyright and license details. */
#define TERMINAL "st"
#define TERMCLASS "St"
#define BROWSER "firefox"
#define SESSION_FILE "/tmp/dwm-session"

/* Bar */
static const int showbar              =  1;
static const int topbar               =  1;
static const int vertpad            = 9;       /* vertical padding of bar */
static const int sidepad            = 0;       /* horizontal padding of bar */
static const float borderalpha  = 0.84;
static const int user_bh              =  0;
static const float baralpha     = 0;
static const int vanishingdmenubar = 1; /* 0 = off, 1 = on */
static const float contour      = 0.63; /* 0.0 = off, 1.0 = opaque */
static const float shadow       = 0.77; /* 0.0 = off, 1.0 = opaque */
static const int tagindicator = 1; /* 0 = rectangle, 1 = underline */


/* Windows */
static const unsigned int borderpx =  3;
static const unsigned int snap     =  3;
static const unsigned int gappih   =  9;
static const unsigned int gappiv   =  9;
static const unsigned int gappoh   =  27;
static const unsigned int gappot   =  8;
static const unsigned int gappob   =  18;
static int smartgaps               =  0;
static const int swallowfloating   =  0;

/* Fonts */
static const char dmenufont[]      =   "sans:size=12:antialias=true:autohint=true";
static const char *fonts[]         = { "sans:size=12:antialias=true:autohint=true",
                                       "Noto Color Emoji:pixelsize=12:antialias=true:autohint=true" };

/* Colors */
static const char fgcolor[]        = "#f0f0f0";
static const char bgcolor[]        = "#000000";
static const char bordercolor[]    = "#414141";
static const char selfgcolor[]     = "#151515";
static const char selbgcolor[]     = "#8577d9";
static const char selbordercolor[] = "#8577d9";
static const char *colors[][3]     = {
/*                           fg          bg          border         */
	[SchemeNorm]     = { fgcolor,    bgcolor,    bordercolor    },
	[SchemeSel]      = { selfgcolor, selbgcolor, selbordercolor },
	[SchemeStatus]   = { fgcolor,    bgcolor,    "#000000"      },
	[SchemeTagsSel]  = { selfgcolor, selbgcolor, "#000000"      },
	[SchemeTagsNorm] = { fgcolor,    bgcolor,    "#000000"      },
	[SchemeTagsUrgent] = { "#f0f0f0", bgcolor,   "#000000"      },
	[SchemeInfoSel]  = { fgcolor,    bgcolor,    "#000000"      },
	[SchemeInfoNorm] = { fgcolor,    bgcolor,    "#000000"      },
};

static float alphas[][3]      = {
/*                           fg          bg          border         */
	[SchemeNorm]     = { OPAQUE,    baralpha,    borderalpha    },
	[SchemeSel]      = { OPAQUE,    OPAQUE,      OPAQUE         },
	[SchemeStatus]   = { OPAQUE,    baralpha,    borderalpha    },
	[SchemeTagsSel]  = { OPAQUE,    OPAQUE,      borderalpha    },
	[SchemeTagsNorm] = { OPAQUE,    baralpha,    borderalpha    },
	[SchemeInfoSel]  = { OPAQUE,    baralpha,    borderalpha    },
	[SchemeInfoNorm] = { OPAQUE,    baralpha,    borderalpha    },
};

typedef struct {
	const char *name;
	const void *cmd;
} Sp;
const char * spcmd1[] = {"st", "-n", "sped", "-g", "80x40", "-e", "dwm-spad1", NULL };

static Sp scratchpads[] = {
	/* name      cmd      */
	{"sped",    spcmd1   },
};

/* Tags */
static const char *tags[] = { "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X" };

static const Rule rules[] = {
	/* class        instance title           tags mask   isfloating  isterminal  noswallow   monitor */
	{ "Gimp",       NULL,    NULL,            0,          0,          0,          0,          -1      },
	{ "firefox",    NULL,    NULL,            0,          0,          0,          0,          -1      },
	{ "St",         NULL,    NULL,            0,          0,          1,          0,          -1      },
	{ "St",         NULL,    "Weater report", 0,          1,          1,          0,          -1      },
	{ "St",         NULL,    "pulsemixer",    0,          1,          1,          0,          -1      },
	{ "St",         NULL,    "calcurse",      0,          1,          1,          0,          -1      },
	{ "St",         NULL,    "btop",          0,          1,          1,          0,          -1      },
	{ "dragon",     NULL,    NULL,            0,          1,          0,          0,          -1      },
	{ "Galculator", NULL,    NULL,            0,          1,          0,          0,          -1      },
	{ "Gcolor3",    NULL,    NULL,            0,          1,          0,          0,          -1      },
	{ "gtaiv.exe",  NULL,    NULL,            0,          0,          0,          0,          -1      },
	{ NULL,         NULL,    "Event Tester",  0,          0,          0,          1,          -1      }, /* xev */
	{ NULL,         "sped",  NULL,            SPTAG(0),   1,          1,          1,          -1      },
	{ NULL,         "spfm",  NULL,            SPTAG(1),   1,          1,          1,          -1      },
	{ NULL,         "spsm",  NULL,            SPTAG(2),   1,          1,          1,          -1      },
};

/* layout(s) */
static const float mfact        = 0.5;
static const int nmaster        =   1;
static const int resizehints    =   0;
static const int lockfullscreen =   0;

#define FORCE_VSPLIT 1
#include "vanitygaps.c"

static const Layout layouts[] = {
	{ "[1]", spiral      },
	{ "[2]", bstackhoriz },
	{ "[3]", tile        },
	{ "[4]", bstack      },
	{ "[5]", grid        },
	{ "[F]", NULL        },
	{  NULL, NULL        },
};

/* key definitions */
#include <X11/XF86keysym.h>

#define MODKEY Mod4Mask
#define TAGKEYS(CHAIN,KEY,TAG) \
	{ MODKEY,                       CHAIN,    KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY,           		XK_t,     KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY,             		XK_w,     KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, CHAIN,    KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

#define STATUSBAR "dwmblocks"

/* commands */
static char dmenumon[2]       = "0";
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", dmenufont, "-nb", bgcolor, "-nf", fgcolor, "-sb", selbgcolor, "-sf", selfgcolor, NULL };
static const char *termcmd[]  = { "st", NULL };
const char *fmcmd[]           = { "st", "-e", "zsh", "-c", "source ~/.config/zsh/.zshrc; lfcd; exec zsh", NULL };
const char *mpcmd[]           = { "st", "-e", "zsh", "-c", "ncmpcpp -q; exec zsh", NULL };
const char *edcmd[]           = { "st", "-e", "zsh", "-c", "$EDITOR; exec zsh", NULL };
const char *topcmd[]          = { "st", "-g", "145x40", "-e", "btop-launch", NULL };
const char *audiocmd[]     = { "st", "-e", "zsh", "-c", "pulsemixer; exec zsh", NULL };
const char *calendarcmd[]        = { "st", "-e", "calcurse-launch", NULL };

#include "shiftview.c"
#include "movestack.c"

static const Key keys[] = {
	/* Modifier	    Chain       Key	         Function	 Argument	       */
	{ MODKEY,             -1,               XK_h,            focusstack,     {.i = -1 }            },
	{ MODKEY,             -1,               XK_j,            focusstack,     {.i = +1 }            },
	{ MODKEY,             -1,               XK_l,            focusstack,     {.i = +1 }            },
	{ MODKEY,             -1,               XK_k,            focusstack,     {.i = -1 }            },
	{ MODKEY|ControlMask, -1,	        XK_j,	         moveresize,	 {.v = (int []){ 0, 25, 0, 0 }}},
	{ MODKEY|ControlMask, -1,	        XK_k,		 moveresize,	 {.v = (int []){ 0, -25, 0, 0 }}},
	{ MODKEY|ControlMask, -1,	        XK_l,	         moveresize,	 {.v = (int []){ 25, 0, 0, 0 }}},
	{ MODKEY|ControlMask, -1,	        XK_h,	         moveresize,	 {.v = (int []){ -25, 0, 0, 0 }}},
	{ MODKEY|Mod1Mask,    -1,	        XK_j,	         moveresize,	 {.v = (int []){ 0, 0, 0, 25 }}},
	{ MODKEY|Mod1Mask,    -1,	        XK_k,		 moveresize,	 {.v = (int []){ 0, 0, 0, -25 }}},
	{ MODKEY|Mod1Mask,    -1,	        XK_l,	         moveresize,	 {.v = (int []){ 0, 0, 25, 0 }}},
	{ MODKEY|Mod1Mask,    -1,	        XK_h,	         moveresize,	 {.v = (int []){ 0, 0, -25, 0 }}},
	{ MODKEY,             -1,               XK_bracketleft,  setmfact,       {.f = -0.05}          },
	{ MODKEY,             -1,               XK_bracketright, setmfact,       {.f = +0.05}          },
	{ MODKEY,             -1,               XK_backslash,    resetmfact,     {0}                   },
	{ MODKEY,             -1,               XK_Up,           cyclelayout,    { .i =  1 }           },
	{ MODKEY,             -1,               XK_Down,         cyclelayout,    { .i = -1 }           },
	{ MODKEY,             -1,               XK_Right,        shiftview,      { .i =  1 }           },
	{ MODKEY,             -1,               XK_Left,         shiftview,      { .i = -1 }           },
	{ MODKEY|ShiftMask,   -1,               XK_h,            movestack,      {.i = -1 }            },
	{ MODKEY|ShiftMask,   -1,               XK_j,            movestack,      {.i = +1 }            },
	{ MODKEY|ShiftMask,   -1,               XK_k,            movestack,      {.i = -1 }            },
	{ MODKEY|ShiftMask,   -1,               XK_l,            movestack,      {.i = +1 }            },
	{ MODKEY,             -1,             	XK_comma,        focusmon,       {.i = -1 }            },
	{ MODKEY,             -1,             	XK_period,       focusmon,       {.i = +1 }            },
	{ MODKEY,   	      XK_w,		XK_comma,        tagmon,         {.i = -1 }            },
	{ MODKEY,	      XK_w,		XK_period,       tagmon,         {.i = +1 }            },
	{ MODKEY,             XK_w,             XK_f,            togglefloating, {0}                   },
	{ MODKEY,             XK_w,             XK_s,            togglesticky,   {0}                   },
	{ MODKEY,      	      -1,               XK_q,            killclient,     {0}                   },
	{ MODKEY,             XK_semicolon,     XK_r,            quit,           {1}                   },
	{ MODKEY,             XK_z,             XK_l,            spawn,          SHCMD("dwm-logout")   },
	{ MODKEY,             XK_z,             XK_r,            spawn,          SHCMD("dwm-reboot")   },
	{ MODKEY,             XK_z,             XK_s,            spawn,          SHCMD("dwm-shutdown") },
	{ MODKEY,             XK_z,             XK_x,            spawn,          SHCMD("slock")        },
	{ MODKEY,             -1,               XK_Return,       zoom,           {0}                   },
     	{ MODKEY,             -1,               XK_i,            incnmaster,     {.i = +1 }            },
     	{ MODKEY,             -1,               XK_u,            incnmaster,     {.i = -1 }            },
     	{ MODKEY,             -1,               XK_o,            resetnmaster,   {0}                   },

        /* Tags */
	TAGKEYS(	      -1,	XK_1,		0)
	TAGKEYS(	      -1,	XK_2,		1)
	TAGKEYS(	      -1,	XK_3,		2)
	TAGKEYS(	      -1,	XK_4,		3)
	TAGKEYS(	      -1,	XK_5,		4)
	TAGKEYS(	      -1,	XK_6,		5)
	TAGKEYS(	      -1,	XK_7,		6)
	TAGKEYS(	      -1,	XK_8,		7)
	TAGKEYS(	      -1,	XK_9,		8)
	TAGKEYS(	      -1,	XK_0,		9)

        /* Layouts */
	{ MODKEY,	      XK_semicolon,	XK_1,		setlayout,	{.v = &layouts[0]} },
	{ MODKEY,	      XK_semicolon,	XK_2,		setlayout,	{.v = &layouts[1]} },
	{ MODKEY,	      XK_semicolon,	XK_3,		setlayout,	{.v = &layouts[2]} },
	{ MODKEY,	      XK_semicolon,	XK_4,		setlayout,	{.v = &layouts[3]} },
	{ MODKEY,	      XK_semicolon,	XK_5,		setlayout,	{.v = &layouts[4]} },
	{ MODKEY,	      XK_semicolon,	XK_f,		setlayout,	{.v = &layouts[5]} },

        /* Run */
        { MODKEY,	      -1,	XK_space,	spawn,		{.v = dmenucmd } },
	{ MODKEY,	      XK_r,	XK_t,		spawn,		{.v = termcmd } },
	{ MODKEY,	      XK_r,	XK_f,		spawn,		{.v = fmcmd } },
	{ MODKEY,	      XK_r,	XK_m,		spawn,		{.v = mpcmd } },
	{ MODKEY,	      XK_r,	XK_n,		togglescratch,	{.ui = 0 } },
	{ MODKEY,	      XK_r,	XK_s,		spawn,	        {.v = topcmd } },
	{ MODKEY,	      XK_r,	XK_b,		spawn,		{.v = (const char*[]){ BROWSER, NULL } } },
	{ MODKEY,	      XK_r,	XK_e,		spawn,		{.v = edcmd } },
	{ MODKEY,	      XK_r,	XK_a,		spawn,		{.v = audiocmd } },
	{ MODKEY,      	      XK_r,	XK_c,		spawn,		{.v = calendarcmd } },

	/* Volume Controls */
        { 0,			-1,	XF86XK_AudioRaiseVolume,	spawn,		SHCMD("pactl set-sink-mute @DEFAULT_SINK@ false ; pactl set-sink-volume @DEFAULT_SINK@ +1%; kill -39 $(pidof dwmblocks)") },
     	{ 0,			-1,	XF86XK_AudioLowerVolume,	spawn,		SHCMD("pactl set-sink-mute @DEFAULT_SINK@ false ; pactl set-sink-volume @DEFAULT_SINK@ -1%; kill -39 $(pidof dwmblocks)" ) },
     	{ 0,			-1,	XF86XK_AudioMute,		spawn,		SHCMD("pactl set-sink-mute @DEFAULT_SINK@ toggle; kill -39 $(pidof dwmblocks)") },

	/* Screenshot */
	{ MODKEY,		XK_s,	XK_s,		spawn,		SHCMD("sshoot -s") },
	{ MODKEY,		XK_s,	XK_x,		spawn,		SHCMD("sshoot -x") },
	{ MODKEY,		XK_s,	XK_1,		spawn,		SHCMD("sshoot 1") },
	{ MODKEY,		XK_s,	XK_2,		spawn,		SHCMD("sshoot 2") },
	{ MODKEY,		XK_s,	XK_3,		spawn,		SHCMD("sshoot 3") },
	{ MODKEY,		XK_s,	XK_4,		spawn,		SHCMD("sshoot 4") },
	{ MODKEY,		XK_s,	XK_5,		spawn,		SHCMD("sshoot 5") },
	{ MODKEY,		XK_s,	XK_6,		spawn,		SHCMD("sshoot 6") },
	{ MODKEY,		XK_s,	XK_7,		spawn,		SHCMD("sshoot 7") },
	{ MODKEY,		XK_s,	XK_8,		spawn,		SHCMD("sshoot 8") },
	{ MODKEY,		XK_s,	XK_9,		spawn,		SHCMD("sshoot 9") },
	{ MODKEY,		XK_s,	XK_0,		spawn,		SHCMD("sshoot 0") },
	{ MODKEY,		XK_s,	XK_minus,	spawn,		SHCMD("sshoot -") },
	{ MODKEY,		XK_s,	XK_equal,	spawn,		SHCMD("sshoot =") },
};

/* Mouse Buttons */
static const Button buttons[] = {
	/* click              mask      button          function        argument */
	{ ClkLtSymbol,        0,        Button1,        cyclelayout,    {.i = +1 }       },
	{ ClkLtSymbol,        0,        Button3,        cyclelayout,    {.i = -1 }       },
	{ ClkLtSymbol,        0,        Button4,        cyclelayout,    {.i = +1 }       },
	{ ClkLtSymbol,        0,        Button5,        cyclelayout,    {.i = -1 }       },
	{ ClkWinTitle,        0,        Button1,        spawn,          {.v = dmenucmd } },
	{ ClkWinTitle,        0,        Button2,        killclient,     {0}              },
	{ ClkWinTitle,        MODKEY,   Button1,        togglefloating, {.v = dmenucmd } },
	{ ClkWinTitle,        MODKEY,   Button3,        togglesticky,   {.v = dmenucmd } },
	{ ClkStatusText,      0,        Button1,        sigstatusbar,   {.i = 1}         },
	{ ClkStatusText,      0,        Button2,        sigstatusbar,   {.i = 2}         },
	{ ClkStatusText,      0,        Button3,        sigstatusbar,   {.i = 3}         },
	{ ClkStatusText,      0,        Button4,        sigstatusbar,   {.i = 4}         },
	{ ClkStatusText,      0,        Button5,        sigstatusbar,   {.i = 5}         },
	{ ClkClientWin,       MODKEY,   Button1,        movemouse,      {0}              },
	{ ClkClientWin,       MODKEY,   Button2,        killclient,     {0}              },
	{ ClkClientWin,       MODKEY,   Button3,        resizemouse,    {0}              },
	{ ClkClientWin,       MODKEY,   Button2,        togglefloating, {0}              },
	{ ClkTagBar,          0,        Button1,        view,           {0}              },
	{ ClkTagBar,          0,        Button3,        toggleview,     {0}              },
	{ ClkTagBar,          0,        Button4,        shiftview,      { .i =  1 }      },
	{ ClkTagBar,          0,        Button5,        shiftview,      { .i = -1 }      },
};
