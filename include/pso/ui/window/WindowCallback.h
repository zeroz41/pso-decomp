#ifndef PSO_UI_WINDOW_WINDOWCALLBACK_H
#define PSO_UI_WINDOW_WINDOWCALLBACK_H

struct TWindowCallBack;
struct WindowDrawContext;

// The callback receives the borrowed window and its draw context for the current frame.
typedef void (*WindowCallback)(TWindowCallBack *window, WindowDrawContext *frame_context);

#endif
