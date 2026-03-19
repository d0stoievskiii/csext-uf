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
			float textWidth = ImGui::CalcTextSize(txt.c_str()).x;
			ImVec2 Pos_ = { Pos.x - textWidth / 2, Pos.y };
			ImGui::GetBackgroundDrawList()->AddText(ImGui::GetFont(), FontSize, Pos_, Color, txt.c_str());
		}
	}

	void ImArtist::textWfont(ImFont* font, std::string text, Vec2 Pos, ImColor Color, float FontSize, bool keepCenter) {
		ImGui::PushFont(font);
		this->text(text, Pos, Color, FontSize, keepCenter);
		ImGui::PopFont();
	}

	void ImArtist::fgtext(std::string txt, Vec2 Pos, ImColor Color, float FontSize, bool keepCenter) {
		if (!keepCenter)
		{
			ImGui::GetWindowDrawList()->AddText(ImGui::GetFont(), FontSize, Pos.toImVec2(), Color, txt.c_str());
		}
		else
		{
			float textWidth = ImGui::CalcTextSize(txt.c_str()).x;
			ImVec2 Pos_ = { Pos.x - textWidth / 2, Pos.y };
			ImGui::GetWindowDrawList()->AddText(ImGui::GetFont(), FontSize, Pos_, Color, txt.c_str());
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

	void ImArtist::fgStrokeText(std::string txt, Vec2 Pos, ImColor Color, float FontSize, bool keepCenter)
	{
		fgtext(txt, Vec2(Pos.x - 1, Pos.y + 1), ImColor(0, 0, 0), FontSize, keepCenter);
		fgtext(txt, Vec2(Pos.x - 1, Pos.y - 1), ImColor(0, 0, 0), FontSize, keepCenter);
		fgtext(txt, Vec2(Pos.x + 1, Pos.y - 1), ImColor(0, 0, 0), FontSize, keepCenter);
		fgtext(txt, Vec2(Pos.x + 1, Pos.y + 1), ImColor(0, 0, 0), FontSize, keepCenter);
		fgtext(txt, Pos, Color, FontSize, keepCenter);
	}

	void ImArtist::rectangle(Vec2 min, Vec2 max, ImColor Color, float Thickness, float Rounding)
	{
		ImGui::GetBackgroundDrawList()->AddRect(min.toImVec2(), max.toImVec2(), Color, Rounding, 0, Thickness);
	}

	void ImArtist::rectangleFilled(Vec2 min, Vec2 max, ImColor Color, float Rounding, int Nums)
	{
		ImDrawList* DrawList = ImGui::GetBackgroundDrawList();
		ImDrawFlags rounding_corners = ImDrawFlags_RoundCornersAll;
		ImVec2 a = min.toImVec2();
		ImVec2 b = max.toImVec2();
		Rounding = ImMin<float>(Rounding, fabsf(max.x) * ((((rounding_corners & ImDrawFlags_RoundCornersTop) == ImDrawFlags_RoundCornersTop) ||\
					(rounding_corners & ImDrawFlags_RoundCornersBottom) == ImDrawFlags_RoundCornersBottom) ? 0.5f : 1.0f) - 1);
		Rounding = ImMin<float>(Rounding, fabsf(max.x) * ((((rounding_corners & ImDrawFlags_RoundCornersLeft) == ImDrawFlags_RoundCornersLeft) || \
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

	void ImArtist::movingCircle(Vec2 center, float radius, ImColor color1, ImColor color2, float thickness, float animation_speed) {
		static float animationOffset = 2 * IM_PI;
		int nSegs = 100;
		float angleStep = 2*IM_PI / nSegs;
		for (int i = 0; i < nSegs; i++) {
			float t = (float)i / (float)nSegs;
			float mixFactor = sin(animationOffset - t * 2 * IM_PI) * 0.5f + 0.5f;
			ImVec4 color = ImLerp(color1, color2, mixFactor);

			float angle1 = -i * angleStep;
			float angle2 = -(i + 1) * angleStep;

			ImVec2 p1 = ImVec2(center.x + cos(angle1) * radius, center.y + sin(angle1) * radius);
			ImVec2 p2 = ImVec2(center.x + cos(angle2) * radius, center.y + sin(angle2) * radius);

			ImGui::GetBackgroundDrawList()->AddLine(p1, p2, ImGui::GetColorU32(color), thickness);
		}
		animationOffset -= animation_speed; // Offset verringern für Uhrzeigersinn-Rotation
		if (animationOffset < 0.0f) {
			animationOffset += 2 * IM_PI;
		}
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
	}

	void ImArtist::MyCheckBox2(const char* str_id, bool* v)
	{
		ImVec2 cursorPos = ImGui::GetCursorScreenPos();
		ImDrawList* DrawList = ImGui::GetWindowDrawList();
		float height = ImGui::GetFrameHeight();
		float width = height * 1.7f;
		float radius = (height / 2) - 2;

		ImGui::InvisibleButton(str_id, ImVec2(width*5, height));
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

	void ImArtist::triangle(Vec2 p1, Vec2 p2, Vec2 p3, Vec2 center, ImColor Color, float Thickness, float rotation_angle) {
		ImDrawList* drawList = ImGui::GetBackgroundDrawList();
		
		if (rotation_angle != 0) {
			p1 = p1.rotate(rotation_angle);
			p2 = p2.rotate(rotation_angle);
			p3 = p3.rotate(rotation_angle);
		}
		p1 = center + p1;
		p2 = center + p2;
		p3 = center + p3;

		//line(p1, p2, Color, Thickness);
		//line(p2, p3, Color, Thickness);
		//line(p3, p1, Color, Thickness);

		drawList->PathLineTo(p1.toImVec2());
		drawList->PathLineTo(p2.toImVec2());
		drawList->PathLineTo(p3.toImVec2());
		drawList->PathFillConvex(Color);

	}
}