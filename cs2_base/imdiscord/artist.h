#pragma once

#include "imgui_wrapper.h"
#include <vector>

namespace imWrapper {

	template <typename T>
	class Singleton
	{
	public:
		static T& get()
		{
			static T instance;
			return instance;
		}
	};

	class ImArtist : public ImWrapper, public Singleton<ImArtist>
	{
	public:
		bool item = true;
		void text(std::string text, Vec2 Pos, ImColor Color, float FontSize = 15, bool keepCenter = false);
		void textWfont(ImFont* font,std::string text, Vec2 Pos, ImColor Color, float FontSize = 15, bool keepCenter = false);
		void StrokeText(std::string Text, Vec2 Pos, ImColor Color, float FontSize = 15, bool keepCenter = false);

		void fgtext(std::string text, Vec2 Pos, ImColor Color, float FontSize = 15, bool keepCenter = true);
		void fgStrokeText(std::string Text, Vec2 Pos, ImColor Color, float FontSize = 15, bool keepCenter = false);

		void rectangle(Vec2 min, Vec2 max, ImColor Color, float Thickness=0, float Rounding = 0);
		void rectangleFilled(Vec2 min, Vec2 max, ImColor Color, float Rounding = 0, int Nums = 15);

		void line(Vec2 From, Vec2 To, ImColor Color, float Thickness = 0);

		void Circle(Vec2 Center, float Radius, ImColor Color, float Thickness = 0, int Num = 50);
		void CircleFilled(Vec2 Center, float Radius, ImColor Color, int Num = 50);
		void movingCircle(Vec2 center, float radius, ImColor color1, ImColor color2, float thickness, float speed);

		void triangle(Vec2 p1, Vec2 p2, Vec2 p3, Vec2 center, ImColor Color, float Thickness = 0, float rotation_angle = 0);

		void ConnectPoints(std::vector<Vec2> Points, ImColor Color, float Thickness = 0);
		void Arc(ImVec2 Center, float Radius, ImColor Color, float Thickness, float Angle_start, float Angle_end, float Nums = 15);

		void MyCheckBox(const char* str_id, bool* v);
		void MyCheckBox2(const char* str_id, bool* v);
		void MyCheckBox3(const char* str_id, bool* v);
		void MyCheckBox4(const char* str_id, bool* v);

		void ShadowRectFilled(Vec2 Pos, Vec2 Size, ImColor RectColor, ImColor ShadowColor, float ShadowThickness, Vec2 ShadowOffset, float Rounding = 0);
		void ShadowCircle(Vec2 Pos, float Radius, ImColor CircleColor, ImColor ShadowColor, float ShadowThickness, Vec2 shadowOffset, int Num = 30);
		bool SlideScalarEx1(const char* label, ImGuiDataType data_type, void* p_data, const void* p_min, const void* p_max, const char* format, ImGuiSliderFlags flags);
	};

	inline imWrapper::ImArtist& artist = imWrapper::ImArtist::get();
}