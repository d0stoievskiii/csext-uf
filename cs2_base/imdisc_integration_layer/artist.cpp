#include "artist.h"

namespace imWrapper {
	void ImArtist::text(std::string txt, Vec2 Pos, ImColor Color, float FontSize, bool keepCenter)
	{
		if (!keepCenter)
		{
			ImGui::GetBackgroundDrawList()->AddText(ImGui::GetFont(), FontSize, Pos.toImVec2(), Color, txt.c_str());
		}
		else
		{
			float textWidth = ImGui::GetFont()->CalcTextSizeA(FontSize, FLT_MAX, 0.f, txt.c_str()).x;
			ImVec2 Pos_ = { Pos.x - textWidth / 2, Pos.y };
			ImGui::GetBackgroundDrawList()->AddText(ImGui::GetFont(), FontSize, Pos_, Color, txt.c_str());
		}
	}

	void ImArtist::StrokeText(std::string txt, Vec2 Pos, ImColor Color, float FontSize, bool keepCenter)
	{
		text(txt, Vec2(Pos.x - 1, Pos.y + 1), ImColor(0, 0, 0), FontSize, keepCenter);
		text(txt, Vec2(Pos.x - 1, Pos.y - 1), ImColor(0, 0, 0), FontSize, keepCenter);
		text(txt, Vec2(Pos.x + 1, Pos.y - 1), ImColor(0, 0, 0), FontSize, keepCenter);
		text(txt, Vec2(Pos.x + 1, Pos.y + 1), ImColor(0, 0, 0), FontSize, keepCenter);
		text(txt, Pos, Color, FontSize, keepCenter);
	}

	void ImArtist::rectangle(Vec2 Pos, Vec2 Size, ImColor Color, float Thickness, float Rounding)
	{
		ImGui::GetBackgroundDrawList()->AddRect(Pos.toImVec2(), (Pos + Size).toImVec2(), Color, Rounding, 0, Thickness);
	}

	void ImArtist::rectangleFilled(Vec2 Pos, Vec2 Size, ImColor Color, float Rounding, int Nums)
	{
		ImDrawList* DrawList = ImGui::GetBackgroundDrawList();
		ImDrawFlags rounding_corners = ImDrawFlags_RoundCornersAll;
		ImVec2 a = Pos.toImVec2();
		ImVec2 b = { Pos.x + Size.x, Pos.y + Size.y };
		Rounding = ImMin<float>(Rounding, fabsf(Size.x) * ((((rounding_corners & ImDrawFlags_RoundCornersTop) == ImDrawFlags_RoundCornersTop) ||\
					(rounding_corners & ImDrawFlags_RoundCornersBottom) == ImDrawFlags_RoundCornersBottom) ? 0.5f : 1.0f) - 1);
		Rounding = ImMin<float>(Rounding, fabsf(Size.x) * ((((rounding_corners & ImDrawFlags_RoundCornersLeft) == ImDrawFlags_RoundCornersLeft) || \
			(rounding_corners & ImDrawFlags_RoundCornersRight) == ImDrawFlags_RoundCornersRight) ? 0.5f : 1.0f) - 1);

		if (Rounding <= 0.0f || rounding_corners == 0)
		{
			DrawList->PathLineTo(a);
			DrawList->PathLineTo(ImVec2(b.x, a.y));
			DrawList->PathLineTo(b);
			DrawList->PathLineTo(ImVec2(a.x, b.y));
		}
		else
		{
			DrawList->PathArcTo(ImVec2(a.x + Rounding, a.y + Rounding), Rounding, IM_PI, (IM_PI / 2.f) * 3.f, Nums);
			DrawList->PathArcTo(ImVec2(b.x - Rounding, a.y + Rounding), Rounding, (IM_PI / 2.f) * 3.f,IM_PI * 2.f , Nums);
			DrawList->PathArcTo(ImVec2(b.x - Rounding, b.y - Rounding), Rounding, 0.f, IM_PI / 2.f, Nums);
			DrawList->PathArcTo(ImVec2(a.x + Rounding, b.y - Rounding), Rounding, IM_PI/2.f, IM_PI, Nums);
		}
		DrawList->PathFillConvex(Color);
	}

	void ImArtist::line(Vec2 from, Vec2 to, ImColor Color, float thickness)
	{
		ImGui::GetBackgroundDrawList()->AddLine(from.toImVec2(), to.toImVec2(), Color, thickness);
	}

	void ImArtist::Circle(Vec2 Center, float radius, ImColor Color, float thickness, int Num)
	{
		ImGui::GetBackgroundDrawList()->AddCircle(Center.toImVec2(), radius, Color, Num, thickness);
	}

	void ImArtist::CircleFilled(Vec2 Center, float radius, ImColor Color, int num)
	{
		ImGui::GetBackgroundDrawList()->AddCircleFilled(Center.toImVec2(), radius, Color, num);
	}

	void ImArtist::ConnectPoints(std::vector<Vec2> Points, ImColor Color, float thickness)
	{
		if (Points.size() <= 0)
			return;
		for (int i = 0; i < Points.size() - 1; i++)
		{
			line(Points[i], Points[i + 1], Color, thickness);
			if (i == Points.size() - 2)
				line(Points[i + 1], Points[0], Color, thickness);
		}
	}

	void ImArtist::Arc(ImVec2 Center, float radius, ImColor Color, float thickness, float angle_start, float angle_end, float Nums)
	{
		ImDrawList* DrawList = ImGui::GetBackgroundDrawList();
		float angle = (angle_end - angle_start) / Nums;
		for (int i = 0; i < Nums; i++)
		{
			float angle_ = i * angle + angle_start - IM_PI / 2;
			DrawList->PathLineTo({ Center.x - radius * cos(angle_), Center.y - radius * sin(angle_) });
		}
		DrawList->PathStroke(Color, false, thickness);
	}

	void ImArtist::MyCheckBox(const char* str_id, bool* v)
	{
		ImVec2 cursorPos = ImGui::GetCursorScreenPos();
		ImDrawList* DrawList = ImGui::GetWindowDrawList();
		float height = ImGui::GetFrameHeight();
		float width = height * 1.7f;
		float radius = (height / 2) - 2;

		ImGui::InvisibleButton(str_id, ImVec2(width, height));
		//if (GetAsyncKeyState(VK_LBUTTON))
		//{
		//	printf("clicked\n");
		//	*v = !(*v);

		//}

		float t = *v ? 1.0f : 0.f;
		ImGuiContext& g = *GImGui;
		float AnimationSpeed = 0.08f;
		if (g.LastActiveId == g.CurrentWindow->GetID(str_id))
		{
			float T_animation = ImSaturate(g.LastActiveIdTimer / AnimationSpeed);
			t = *v ? (T_animation) : (1.0f - T_animation);
		}

		ImU32 Color;
		if (ImGui::IsItemClicked())
		{
			Color = ImGui::GetColorU32(ImLerp(ImVec4(0.85f, 0.24f, 0.15f, 1.0f), ImVec4(0.55f, 0.85f, 0.13f, 1.000f), t));
			*v = !(*v);
		}
		else
			Color = ImGui::GetColorU32(ImLerp(ImVec4(0.9f, 0.29f, 0.2f, 1.0f), ImVec4(0.6f, 0.9f, 0.18f, 1.000f), t));

		DrawList->AddRectFilled(ImVec2(cursorPos.x, cursorPos.y), ImVec2(cursorPos.x + width, cursorPos.y + height), Color, height);
		DrawList->AddCircleFilled(ImVec2(cursorPos.x + radius + t * (width - radius * 2) + (t == 0 ? 2 : -2), cursorPos.y + radius + 2), radius, IM_COL32(255, 255, 255, 255), 360);
		DrawList->AddCircle(ImVec2(cursorPos.x + radius + t * (width - radius * 2) + (t == 0 ? 2 : -2), cursorPos.y + radius + 2), radius, IM_COL32(20, 20, 20, 80), 360, 1);

		ImGui::SameLine();
		ImGui::Text(str_id);
		Sleep(50);
	}

	void ImArtist::MyCheckBox2(const char* str_id, bool* v)
	{
		ImVec2 cursorPos = ImGui::GetCursorScreenPos();
		ImDrawList* DrawList = ImGui::GetWindowDrawList();
		float height = ImGui::GetFrameHeight();
		float width = height * 1.7f;
		float radius = (height / 2) - 2;

		ImGui::InvisibleButton(str_id, ImVec2(width, height));
		if (ImGui::IsItemClicked())
			*v = !(*v);

		float t = *v ? 1.0f : 0.f;
		ImGuiContext& g = *GImGui;
		float AnimationSpeed = 0.15f;
		if (g.LastActiveId == g.CurrentWindow->GetID(str_id))
		{
			float T_animation = ImSaturate(g.LastActiveIdTimer / AnimationSpeed);
			t = *v ? (T_animation) : (1.0f - T_animation);
		}

		ImU32 Color;
		if (ImGui::IsItemHovered())
			Color = ImGui::GetColorU32(ImLerp(ImVec4(0.85f, 0.24f, 0.15f, 1.0f), ImVec4(0.55f, 0.85f, 0.13f, 1.000f), t));
		else
			Color = ImGui::GetColorU32(ImLerp(ImVec4(0.9f, 0.29f, 0.2f, 1.0f), ImVec4(0.6f, 0.9f, 0.18f, 1.000f), t));

		DrawList->AddRectFilled(ImVec2(cursorPos.x, cursorPos.y), ImVec2(cursorPos.x + width, cursorPos.y + height), Color, height);
		DrawList->AddCircleFilled(ImVec2(cursorPos.x + radius + 2 + t * (width - (radius * 2) * 2), cursorPos.y + radius + 2), radius +2, IM_COL32(255, 255, 255, 255), 360);
		DrawList->AddCircleFilled(ImVec2(cursorPos.x + radius + t * (width - radius * 2) + (t == 0 ? 2 : -2), cursorPos.y + radius + 2), radius, IM_COL32(230, 230, 230, 255), 360);
		if (*v)
			DrawList->AddText(ImVec2(cursorPos.x + 45, cursorPos.y + 2), ImColor(255, 255, 255, 255), str_id);
		else
			DrawList->AddText(ImVec2(cursorPos.x + 45, cursorPos.y + 2), ImColor(185, 185, 185, 255), str_id);
	}
}