/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_VIDEO_SUBSYSTEM_H
#define DW_VIDEO_SUBSYSTEM_H

#include "subsystem.h"

#include <SDL3/SDL_video.h>

namespace dw {

class video_subsystem : public subsystem {
	DW_MAKE_OBJECT(video_subsystem, subsystem, super::get_default_lifetime())
	DW_MAKE_SUBSYSTEM(video_subsystem)

public:
	void on_init() override;
	void on_cleanup() override;

	void swap_buffers() const;

private:
	SDL_Window* m_window = nullptr;
	SDL_GLContext m_glContext = nullptr;
};

} /* namespace dw */

#endif /* DW_VIDEO_SUBSYSTEM_H */
