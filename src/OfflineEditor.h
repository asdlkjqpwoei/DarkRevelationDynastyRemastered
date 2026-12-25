#pragma once
#include "Controls.h"

struct EditorRow
{
	Wide Name;
	GameValue Value;
	GameValue Limit;
	GameValue Original;
};

class OfflineEditor
{
	public:
		inline bool Available() const { return Hero != 0; }

		inline const std::array<EditorRow, 7>& Rows() const { return Values; }

		inline size_t Selection() const { return Selected; }

		void Apply(Engine& Session) const;
		void Begin(Engine& Session);
		void Edit(int Source, int Action);

	protected:
		static GameValue CurrentHero(Engine& Session);

	private:
		std::array<EditorRow, 7> Values{};
		GameValue Hero = 0;
		size_t Selected = 0;
		bool Typing = false;
};
