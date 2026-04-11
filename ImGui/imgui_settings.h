#include "imgui.h"

namespace c {
	inline ImVec4 accent = ImColor(193, 154, 164, 255); // ignore this garbage

	namespace background {

		inline ImVec4 bg = ImColor(21, 21, 21, 255);
		inline ImVec4 bg2 = ImColor(13, 13, 13, 255);

		inline ImVec2 size = ImVec2(950, 750);
		inline float rounding = 8.f;
	}

	namespace child {

		inline ImVec4 bg = ImColor(27, 27, 27, 255);
		inline ImVec4 border = ImColor(37, 37, 37, 255);
		inline ImVec4 border2 = ImColor(45, 45, 45, 255);
		inline ImVec4 border_text = ImColor(113, 113, 113, 255);


		inline float rounding = 8.f;
	}

	namespace tabs {

		inline ImVec4 bg_active = ImColor(45, 45, 45, 255);
		inline ImVec4 bg_hov = ImColor(40, 40, 40, 255);
		inline ImVec4 bg = ImColor(34, 34, 34, 255);

		inline float rounding = 4.f;

	}

	namespace checkbox {
		inline ImVec4 checkmark_active = ImColor(255, 255, 255, 0);
		inline ImVec4 checkmark_inactive = ImColor(87, 83, 78, 0);

		inline ImVec4 i_border = ImColor(45, 45, 45, 255);
		inline ImVec4 i_bg_hov = ImColor(35, 35, 35, 255);
		inline ImVec4 i_bg = ImColor(23, 23, 23, 255);

		inline float rounding = 1.5f;
	}

	namespace slider {

		inline ImVec4 circle = ImColor(220, 220, 220, 255);
		inline ImVec4 circle2 = ImColor(180, 180, 180, 255);

		inline ImVec4 i_border = ImColor(45, 45, 45, 255);
		inline ImVec4 i_bg_hov = ImColor(35, 35, 35, 255);
		inline ImVec4 i_bg = ImColor(23, 23, 23, 255);

		inline float rounding = 30.f;
	}

	namespace input_text {

		inline ImVec4 i_bg_selected = ImColor(35, 35, 35, 255);

		inline ImVec4 i_border = ImColor(45, 45, 45, 255);
		inline ImVec4 i_bg_hov = ImColor(35, 35, 35, 255);
		inline ImVec4 i_bg = ImColor(23, 23, 23, 255);

		inline float rounding = 0.f;
	}

	namespace keybind {
		inline ImVec4 i_border = ImColor(45, 45, 45, 255);
		inline ImVec4 i_bg_hov = ImColor(35, 35, 35, 355);
		inline ImVec4 i_bg = ImColor(23, 23, 23, 45);

		inline float rounding = 3.f;
	}

	namespace combo {

		inline ImVec4 i_bg_selected = ImColor(35, 35, 35, 255);

		inline ImVec4 i_border = ImColor(45, 45, 45, 255);
		inline ImVec4 i_bg_hov = ImColor(35, 35, 35, 255);
		inline ImVec4 i_bg = ImColor(23, 23, 23, 255);

		inline float rounding = 0.f;
	}

	namespace selectable {

		inline ImVec4 i_bg_hov = ImColor(75, 75, 75, 255);
		inline ImVec4 i_bg = ImColor(55, 55, 55, 255);

		inline float rounding = 4.f;
	}

	namespace scroll {

		inline ImVec4 i_bg_hov = ImColor(65, 65, 65, 255);
		inline ImVec4 i_bg = ImColor(45, 45, 45, 255);

		inline float rounding = 30.f;
	}

	namespace picker {
		inline ImVec4 i_border = ImColor(45, 45, 45, 255);
		inline ImVec4 i_bg = ImColor(35, 35, 35, 255);

		inline float rounding = 0.f;
	}

	namespace button {
		inline ImVec4 i_border = ImColor(45, 45, 45, 255);
		inline ImVec4 i_bg = ImColor(35, 35, 35, 255);

		inline float rounding = 4.f;

	}

	namespace text {
		inline ImVec4 text_active = ImColor(255, 255, 255, 255);
		inline ImVec4 text_hov = ImColor(255, 255, 255, 150);
		inline ImVec4 text = ImColor(255, 255, 255, 100);
	}

}
