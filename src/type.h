/*
 * BSD 2-Clause License
 * Copyright (c) 2024, Yazeed Alharthi
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *	  1. Redistributions of source code must retain the above copyright
 *	  notice, this list of conditions and the following disclaimer.
 *
 *	  2. Redistributions in binary form must reproduce the above copyright
 *	  notice, this list of conditions and the following disclaimer in the
 *	  documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
 * IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
 * TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
 * PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
 * TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef ZWM_TYPE_H
#define ZWM_TYPE_H

#include <stdbool.h>
#include <stdint.h>
#include <sys/types.h>
#include <xcb/randr.h>
#include <xcb/xcb.h>
#include <xcb/xcb_event.h>
#include <xcb/xcb_ewmh.h>
#include <xcb/xcb_icccm.h>
#include <xcb/xproto.h>

#define WINDOW_X		(XCB_CONFIG_WINDOW_X)
#define WINDOW_Y		(XCB_CONFIG_WINDOW_Y)
#define WINDOW_W		(XCB_CONFIG_WINDOW_WIDTH)
#define WINDOW_H		(XCB_CONFIG_WINDOW_HEIGHT)
#define S_NOTIFY		(XCB_EVENT_MASK_SUBSTRUCTURE_NOTIFY)
#define S_REDIRECT		(XCB_EVENT_MASK_SUBSTRUCTURE_REDIRECT)

#define MOVE_RESIZE		(WINDOW_X | WINDOW_Y | WINDOW_W | WINDOW_H)
#define MOVE			(WINDOW_X | WINDOW_Y)
#define RESIZE			(WINDOW_W | WINDOW_H)
#define SUBSTRUCTURE	(S_NOTIFY | S_REDIRECT)

#define PROPERTY_CHANGE (XCB_EVENT_MASK_PROPERTY_CHANGE)
#define FOCUS_CHANGE	(XCB_EVENT_MASK_FOCUS_CHANGE)
#define ENTER_WINDOW	(XCB_EVENT_MASK_ENTER_WINDOW)
#define LEAVE_WINDOW	(XCB_EVENT_MASK_LEAVE_WINDOW)
#define BUTTON_PRESS	(XCB_EVENT_MASK_BUTTON_PRESS)
#define BUTTON_RELEASE	(XCB_EVENT_MASK_BUTTON_RELEASE)
#define POINTER_MOTION	(XCB_EVENT_MASK_POINTER_MOTION)

#define ALT				(XCB_MOD_MASK_1)
#define SUPER			(XCB_MOD_MASK_4)
#define SHIFT			(XCB_MOD_MASK_SHIFT)
#define CTRL			(XCB_MOD_MASK_CONTROL)
#define CLICK_TO_FOCUS	(XCB_BUTTON_INDEX_1)

#define CLIENT_EVENT_MASK                                                      \
	(PROPERTY_CHANGE | FOCUS_CHANGE | ENTER_WINDOW | LEAVE_WINDOW)

#define ROOT_EVENT_MASK                                                        \
	(SUBSTRUCTURE | BUTTON_PRESS | FOCUS_CHANGE | ENTER_WINDOW)

#define MASTER_RATIO		 0.70
#define NUMBER_OF_DESKTOPS	 7
#define WM_NAME				 "zwm"
#define WM_CLASS_NAME		 "null"
#define WM_INSTANCE_NAME	 "null"
#define CAP					 3
#define MAXLEN				 (2 << 7)
#define DLEN				 (2 << 4)
#define NULL_STR			 "N/A"		   /* default null string value */
#define MONITOR_NAME		 "DEF_MONITOR" /* default monitor name */
#define ROOT_WINDOW			 "root ZWM"	   /* root window name */
#define W_GAP				 10			   /* default window gap */
#define NORMAL_BORDER_COLOR	 0x30302f	   /* default inactive border color */
#define ACTIVE_BORDER_COLOR	 0x83a598	   /* default active border color */
#define BORDER_WIDTH		 2			   /* default border width */
#define FOCUS_FOLLOW_POINTER true		   /* default focus follows mouse */
#define FOCUS_FOLLOW_SPAWN	 false		   /* default focus follows spawn */
#define RESTORE_LAST_FOCUS	 false		   /* default restore last window */
#define SMART_GAPS			 false		   /* default smart gaps */
#define SMART_BORDERS		 false		   /* default smart borders */
#define SMART_SINGLE_WINDOW	 false		   /* default smart single window */

/* type aliases */
typedef xcb_connection_t	  xcb_conn_t;
typedef xcb_generic_error_t	  xcb_error_t;
typedef xcb_void_cookie_t	  xcb_cookie_t;
typedef xcb_ewmh_connection_t xcb_ewmh_conn_t;
typedef xcb_generic_event_t	  xcb_event_t;

/* Visibility type returned by _leaf_visibility_() in view.h. */
typedef enum {
	LEAF_VISIBLE_TILED,	   /* map + apply geometry */
	LEAF_HIDDEN_TILED,	   /* unmap */
	LEAF_VISIBLE_FLOATING, /* map + apply floating geometry */
	LEAF_IGNORED,		   /* internal node, skip this */
} leaf_visibility_t;

typedef enum {
	HORIZONTAL_TYPE,
	VERTICAL_TYPE,
	DYNAMIC_TYPE
} split_type_t;

typedef enum {
	HORIZONTAL_FLIP,
	VERTICAL_FLIP
} flip_t;

typedef enum {
	GROW = 1, /* increase window size */
	SHRINK	  /* decrease window size */
} resize_t;

typedef enum {
	HORIZONTAL_DIR = 1,
	VERTICAL_DIR,
} resize_dir_t;

typedef enum {
	LEFT = 1, /* move left */
	RIGHT,	  /* move right */
	UP,		  /* move up */
	DOWN,	  /* move down */
	NONE	  /* no direction */
} direction_t;

typedef enum {
	NEXT = 1,
	PREV
} traversal_t;

typedef enum {
	ERROR,
	INFO,
	DEBUG,
	WARNING
} log_level_t;

/* predefined cursor types */
typedef enum {
	CURSOR_POINTER = 0, /* standard pointer */
	CURSOR_WATCH,		/* busy/wait cursor */
	CURSOR_MOVE,		/* move window cursor */
	CURSOR_XTERM,		/* text selection cursor, i think */
	CURSOR_NOT_ALLOWED, /* action not permitted */
	CURSOR_HAND2,		/* clickable item cursor */
	CURSOR_MAX			/* maximum cursor types */
} cursor_t;

/* bit flags to determine the change in monitors' state */
typedef enum {
	_NONE		 = (1 << 0), /* 00000001  no state change */
	CONNECTED	 = (1 << 1), /* 00000010  monitor connected */
	DISCONNECTED = (1 << 2), /* 00000100  monitor disconnected */
	LAYOUT		 = (1 << 3), /* 00001000  layout changed */
	/* note: layout also indcates changes in resoltuions, positions, or scale
	 * and oreintation */
} monitor_state_t;

typedef enum {
	MOUSE_OP_NONE = 0,
	MOUSE_OP_MOVE_FLOATING,
	MOUSE_OP_RESIZE_FLOATING,
	MOUSE_OP_RESIZE_TILED,
} mouse_op_t;

enum {
	RESIZE_EDGE_LEFT   = (1 << 0),
	RESIZE_EDGE_RIGHT  = (1 << 1),
	RESIZE_EDGE_TOP	   = (1 << 2),
	RESIZE_EDGE_BOTTOM = (1 << 3),
};

typedef struct {
	uint16_t previous_x, previous_y;
	uint16_t current_x, current_y;
} posxy_t;

/* defines a rectangle (the window area or the tile/section area).
 * note: x and y can be signed (negative or positive), for example when a
 * portion of a window goes out of the visible area of the screen.
 */
typedef struct {
	int16_t	 x;
	int16_t	 y;
	uint16_t width;
	uint16_t height;
} rectangle_t;

typedef struct {
	int16_t top;
	int16_t right;
	int16_t bottom;
	int16_t left;
} padding_t;

typedef enum {
	TILED,	   /* automatically tiled */
	FLOATING,  /* freely movable */
	FULLSCREEN /* occupies entire screen */
} state_t;

typedef enum {
	DEFAULT = 1, /* standard manual tiling */
	MASTER,		 /* master-stack layout */
	STACK,		 /* stacked windows */
	GRID,		 /* grid-based layout */
	MONOCLE,	 /* one maximised window, others hidden */
	THREE_COL,	 /* left stack | center master | right stack */
	DECK		 /* master left, cycling stack right */
} layout_t;

typedef enum {
	WINDOW_TYPE_NORMAL		 = 1,
	WINDOW_TYPE_DOCK		 = 2,
	WINDOW_TYPE_TOOLBAR_MENU = 3,
	WINDOW_TYPE_UTILITY		 = 4,
	WINDOW_TYPE_SPLASH		 = 5,
	WINDOW_TYPE_DIALOG		 = 6,
	WINDOW_TYPE_NOTIFICATION = 7,
	WINDOW_TYPE_DESKTOP		 = 8,
	WINDOW_TYPE_UNKNOWN		 = -1
} ewmh_window_type_t;

typedef enum {
	STATE_UNSUPPORTED = 0,
	STATE_FULLSCREEN,
	STATE_BELOW,
	STATE_ABOVE,
	STATE_HIDDEN,
	STATE_STICKY,
	STATE_DEMANDS_ATTENTION
} window_state_type_t;

typedef enum {
	STATE_ACTION_INVALID = 0,
	STATE_ACTION_REMOVE,
	STATE_ACTION_ADD,
	STATE_ACTION_TOGGLE
} window_state_action_t;

typedef enum {
	CLIENT_MESSAGE_UNSUPPORTED = 0,
	CLIENT_MESSAGE_CURRENT_DESKTOP,
	CLIENT_MESSAGE_WINDOW_STATE,
	CLIENT_MESSAGE_ACTIVE_WINDOW,
	CLIENT_MESSAGE_WINDOW_DESKTOP,
	CLIENT_MESSAGE_CLOSE_WINDOW
} client_message_type_t;

/* window map state types for checking window visibility */
typedef enum {
	WIN_MAP_STATE_UNMAPPED =
		XCB_MAP_STATE_UNMAPPED, /* 0 - window is unmapped */
	WIN_MAP_STATE_UNVIEWABLE =
		XCB_MAP_STATE_UNVIEWABLE, /* 1 - window is unviewable */
	WIN_MAP_STATE_VIEWABLE =
		XCB_MAP_STATE_VIEWABLE, /* 2 - window is viewable */
	WIN_MAP_STATE_ANY = 0xFF	/* match any state */
} win_map_state_t;

typedef struct icccm_props_t icccm_props_t;
struct icccm_props_t {
	bool take_focus;
	bool input_hint;
	bool delete_window;
};

/* bitmask enum for _NET_WM_STATE */
typedef enum {
	EWMH_STATE_NONE			= 0,
	EWMH_STATE_ABOVE		= 1u << 0,
	EWMH_STATE_BELOW		= 1u << 1,
	EWMH_STATE_FULLSCREEN	= 1u << 2,
	EWMH_STATE_MODAL		= 1u << 3,
	EWMH_STATE_HIDDEN		= 1u << 4,
	EWMH_STATE_STICKY		= 1u << 5,
	EWMH_STATE_DEMANDS_ATTN = 1u << 6,
} ewmh_state_t;

typedef enum {
	LAYER_DESKTOP	 = 0, /* if you later add WINDOW_TYPE_DESKTOP */
	LAYER_BELOW		 = 1,
	LAYER_NORMAL	 = 2,
	LAYER_ABOVE		 = 3,
	LAYER_FULLSCREEN = 4,
} layer_t;

/* defines the client, like an opened application like firefox of a text editor.
 * every leaf node in the tree contains a non-null client, internal nodes ALWAYS
 * have null clients.
 */
typedef struct {
	/*char			 class_name[MAXLEN];*/
	/*char			 wm_name[MAXLEN];*/
	xcb_window_t	   window;
	xcb_window_t	   transient_for; /* from WM_TRANSIENT_FOR (0 if none) */
	xcb_atom_t		   type;
	uint32_t		   border_width;
	uint32_t		   mru_seq; /* bump on focus/raise */
	xcb_size_hints_t   size_hints;
	ewmh_state_t	   ewmh_state; /* from _NET_WM_STATE (bitmask enum) */
	icccm_props_t	   props;
	ewmh_window_type_t ewmh_type; /* from _NET_WM_WINDOW_TYPE */
	state_t			   state;
	bool			   override_redirect; /* from X attributes */
} client_t;

typedef struct {
	client_t *c;
	uint64_t  key;
} stack_item_t;

/* types for tree nodes */
typedef enum {
	ROOT_NODE = 1, /* root usually holds the full rectangle of the screen */
	INTERNAL_NODE, /* internal nodes hold screen sections/tiles only */
	EXTERNAL_NODE  /* external nodes hold the actual windows */
} node_type_t;

/* the definition of the tree node */
typedef struct node_t node_t;
struct node_t {
	node_t	   *parent; /* a pointer to the parent, needed when traversing up */
	node_t	   *first_child;
	node_t	   *second_child;
	client_t   *client; /* the actual window this node hold, if it's a leaf */
	rectangle_t rectangle; /* the position and size for this node */
	rectangle_t floating_rectangle;
	node_type_t node_type;	  /* node type */
	split_type_t split_type;  /* split orientation for DEFAULT layout */
	double		 split_ratio; /* split ratio for DEFAULT layout */
	bool		 is_focused;  /* whether or not this guy is focused */
	bool		 is_master;	  /* whether this node is the master node */
};

/* the defintion of a desktop.
 * each desktop has its own tree and layout.
 * the wm could have up to 10 desktops.
 */
typedef struct {
	node_t		*tree; /* the tree in this desktop */
	/* node_t	*node;		 focused node */
	xcb_window_t last_focused;
	node_t		*logical_focus; /* the tiled node this layout remembers as
								 * selected; separate from X input focus so
								 * focusing a floating window does not erase
								 * the MONOCLE/DECK tiled selection */
	uint16_t	 id;			/* the number of this desktop */
	uint16_t	 n_count;	 /* the number of active windows/external nodes */
	layout_t	 layout;	 /* the layout (master, default, stack) */
	bool		 is_focused; /* whether this is focused, only focused desktops
							  * are rendered */
	char name[DLEN]; /* the name, it stringfeis the index of this desktop */
} desktop_t;

/* monitor representation (also a linked list of monitors).
 * It is a physical output on your graphics driver, and it usually corresponds
 * to one connected screen.
 * Each monitore has its own virtual desktops by default */
typedef struct monitor_t monitor_t;
struct monitor_t {
	desktop_t		 **desktops;	/* array of desktops */
	desktop_t		  *desk;		/* focused desktop */
	monitor_t		  *next;		/* next monitor in list */
	rectangle_t		   rectangle;	/* monitor dimensions */
	padding_t		   padding;		/* EWMH strut padding */
	xcb_randr_output_t randr_id;	/* randr output id, used with xrnadr */
	xcb_window_t	   root;		/* the root window on this monitor */
	uint32_t		   id;			/* monitor identifier, used with xinerama */
	uint32_t		   mru_counter; /* per-monitor MRU counter */
	uint16_t		   n_of_desktops; /* total desktops, defined in
									   * the config file  */
	char			   name[DLEN];	  /* monitor name (e.g. HDMI or eDP) */
	bool			   is_wired;	  /* connection status */
	bool			   is_focused;	  /* focus status */
	bool			   is_occupied;	  /* window presence */
	bool			   is_primary;	  /* primary monitor */
};

/* window manager global state */
typedef struct {
	xcb_connection_t	  *connection;	/* xcb connection */
	xcb_ewmh_connection_t *ewmh;		/* ewmh connection */
	xcb_screen_t		  *screen;		/* global screen */
	xcb_window_t		   root_window; /* root window */
	split_type_t		   split_type;	/* current split type */
	uint8_t				   screen_nbr;	/* screen number */
} wm_t;

/* argument structure for key bindings */
typedef struct {
	char	   **cmd;  /* command arguments, used for execp family actions */
	uint8_t		 argc; /* argument count */
	uint8_t		 idx;  /* target index, used for desktop switching */
	resize_t	 r;	   /* resize operation */
	resize_dir_t rd;   /* resize direction */
	layout_t	 t;	   /* layout type */
	traversal_t	 tr;   /* traversal direction */
	direction_t	 d;	   /* movement direction */
	state_t		 s;	   /* window state, used to change window state */
} arg_t;

/* key binding structure. used for the global fallback array in zwm.c */
typedef struct {
	uint32_t	 mod;		 /* modifier key */
	xcb_keysym_t keysym;	 /* key symbol */
	xcb_keycode_t keycode;	 /* physical keycode resolved from keysym */
	int (*execute)(arg_t *); /* action function */
	arg_t *arg;				 /* function arguments */
} _key__t;

/* config key structure (linked list),
 * represents the keys in the config file
 */
typedef struct conf_key_t conf_key_t;
struct conf_key_t {
	int (*execute)(arg_t *); /* action function */
	arg_t		*arg;		 /* function arguments */
	conf_key_t	*next;		 /* next key */
	uint32_t	 mod;		 /* modifier key */
	xcb_keysym_t keysym;	 /* key symbol */
	xcb_keycode_t keycode;	 /* physical keycode resolved from keysym */
};

/* function mapping structure */
typedef struct {
	char *func_name;		 /* function name */
	int (*execute)(arg_t *); /* function pointer */
} conf_mapper_t;

/* key mapping structure */
typedef struct {
	char		 key[16]; /* key representation */
	xcb_keysym_t keysym;  /* key symbol */
} key_mapper_t;

/* window manager configuration */
typedef struct {
	uint16_t border_width;		   /* window border width */
	uint16_t window_gap;		   /* spacing between windows */
	uint32_t active_border_color;  /* focused window border color */
	uint32_t normal_border_color;  /* unfocused window border color */
	int		 virtual_desktops;	   /* number of virtual desktops */
	bool	 focus_follow_pointer; /* mouse focus tracking */
	bool	 focus_follow_spawn;   /* focus redirection tracking */
	bool	 restore_last_focus;
	/* restore previously focused window when switching
								desktops (if layout != STACK) */
	bool	 smart_gaps;		   /* no gaps in monocle/stack */
	bool	 smart_borders;		   /* no borders in monocle/stack */
	bool	 smart_single_window;  /* apply both to a lone tiled window too */
} config_t;

/* drag state helps tracks active drag session */
typedef struct {
	xcb_window_t window;   /* window being dragged */
	node_t		*src_node; /* original node */
	int16_t		 start_x;  /* initial cursor x */
	int16_t		 start_y;  /* initial cursor y */
	bool		 active;   /* drag in progress */
	bool		 kbd_mode; /* keyboard-driven drag */
	int16_t		 cur_x, cur_y;
	node_t		*last_target; /* cached target leaf for preview */
	bool		 preview_active;
	desktop_t	*original_desktop;
	rectangle_t	 original_rect;
} drag_state_t;

typedef struct {
	mouse_op_t	 op;
	xcb_window_t window;
	node_t		*node;
	node_t		*parent;
	int16_t		 start_x;
	int16_t		 start_y;
	rectangle_t	 start_rect;
	split_type_t split_type;
	double		 start_ratio;
	int16_t		 first_size;
	int16_t		 avail;
	uint8_t		 edges;
} mouse_state_t;

typedef struct strut_window_node_t {
	xcb_window_t				win;
	struct strut_window_node_t *next;
} strut_win_node_t;

/* window rule structure (linked list) */
typedef struct rule_t rule_t;
struct rule_t {
	rule_t *next;		   /* next rule in list */
	int		desktop_id;	   /* target desktop, if desired */
	state_t state;		   /* default window state */
	char	win_name[256]; /* window name pattern */
};

/* queue node */
typedef struct queue_node_t queue_node_t;
struct queue_node_t {
	queue_node_t *next;		 /* next queue node */
	queue_node_t *prev;		 /* previous queue node */
	node_t		 *tree_node; /* tree node reference */
};

/* queue structure for level-order tree traversal */
typedef struct {
	queue_node_t *front; /* front of queue */
	queue_node_t *rear;	 /* rear of queue */
	size_t		  size;	 /* number of items in queue */
} queue_t;

/* event handler registration structure */
typedef struct {
	uint8_t type;
	int (*handle)(const xcb_generic_event_t *);
} event_handler_entry_t;

#endif /* ZWM_TYPE_H */
