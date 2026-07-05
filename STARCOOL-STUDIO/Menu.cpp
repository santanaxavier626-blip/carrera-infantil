#include "menu.h"
#include <string>
#include <algorithm>
#include <vector>
#include "STARCOOLSTUDIO/sync_with_py.h"
#include "STARCOOLSTUDIO/sync_entities.h"

// Color state for UI
float colSkeleton[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
float colSkeletonVis[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
float colBox[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
float colLine[4] = { 1.0f, 0.0f, 0.0f, 1.0f };
float colLineBot[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

std::map<std::string, ImColor> esp_colors = {
	{"cESP_Skeleton", ImColor(255, 255, 255, 255)},
	{"cESP_SkeletonHidden", ImColor(180, 180, 180, 200)},
	{"cESP_LineBots", ImColor(0, 255, 0, 255)},
	{"cESP_LineBotsHidden", ImColor(0, 150, 0, 200)},
	{"cESP_Line", ImColor(255, 0, 0, 255)},
	{"cESP_LineHidden", ImColor(150, 0, 0, 200)},
	{"cESP_Box", ImColor(255, 255, 255, 255)},
	{"cESP_BoxHidden", ImColor(180, 180, 180, 200)}
};


void Menu::start()
{
    bool changed = false;
    ImGui::SetNextWindowSize(ImVec2(680 * dpi_scale, 600 * dpi_scale));
    ImGui::Begin("Menu", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoBackground);
    {
        ImGuiStyle& s = ImGui::GetStyle();

        s.Colors[ImGuiCol_WindowBg] = ImColor(60, 65, 80, 60);
        s.Colors[ImGuiCol_ChildBg] = ImColor(20, 20, 20, 255);
        s.Colors[ImGuiCol_PopupBg] = ImColor(26, 26, 26, 255);
        s.Colors[ImGuiCol_Text] = ImColor(120, 120, 120, 255);
        s.Colors[ImGuiCol_TextDisabled] = ImColor(100, 100, 100, 255);
        s.Colors[ImGuiCol_Border] = ImColor(28, 28, 28, 255);
        s.Colors[ImGuiCol_TextSelectedBg] = ImColor(25, 22, 33, 100);

        s.Colors[ImGuiCol_ScrollbarGrab] = ImColor(24, 24, 24, 255);
        s.Colors[ImGuiCol_ScrollbarGrabHovered] = ImColor(24, 24, 24, 255);
        s.Colors[ImGuiCol_ScrollbarGrabActive] = ImColor(24, 24, 24, 255);

        s.WindowBorderSize = 0;
        s.WindowPadding = ImVec2(0, 0);
        s.WindowRounding = 5.f;
        s.PopupBorderSize = 0.f;
        s.PopupRounding = 5.f;
        s.ChildRounding = 7;
        s.ChildBorderSize = 1.f;
        s.FrameBorderSize = 1.0f;
        s.ScrollbarSize = 3.0f;
        s.FrameRounding = 5.f;
        s.ItemSpacing = ImVec2(0, 20);
        s.ItemInnerSpacing = ImVec2(10, 0);

        const auto& p = ImGui::GetWindowPos();


        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
        ImGui::BeginChild("G-Tab", ImVec2(130 * dpi_scale, 600 * dpi_scale), false);
        {
            ImGui::GetForegroundDrawList()->AddText(tab_text3, 28 * dpi_scale, ImVec2(16 * dpi_scale + p.x, 12 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "STARCOOL");
            ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(0 + p.x, 0 + p.y), ImVec2(205 * dpi_scale + p.x, 600 * dpi_scale + p.y), ImGui::GetColorU32(colors::Tab_Child), s.WindowRounding);

            ImGui::SetCursorPosY(60);

            ImGui::SetWindowFontScale(dpi_scale);
            if (ImGui::Tab("H", "Aimbot", "Aim", 0 == Gui::tabs, ImVec2(110 * dpi_scale, 35 * dpi_scale))) Gui::tabs = 0;
            if (ImGui::Tab("F", "Visuals", "Esp", 2 == Gui::tabs, ImVec2(110 * dpi_scale, 35 * dpi_scale))) Gui::tabs = 2;
            if (ImGui::Tab("E", "Misc", "Other", 3 == Gui::tabs, ImVec2(110 * dpi_scale, 35 * dpi_scale))) Gui::tabs = 3;

        }ImGui::EndChild();


        ImGui::PopStyleColor();

        ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(0 + p.x, 0 + p.y), ImVec2(680 * dpi_scale + p.x, 600 * dpi_scale + p.y), ImGui::GetColorU32(colors::main_color), s.WindowRounding);

        ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(0 + p.x, 575 * dpi_scale + p.y), ImVec2(680 * dpi_scale + p.x, 600 * dpi_scale + p.y), ImGui::GetColorU32(colors::lite_color), s.WindowRounding);

        //   ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(0 + p.x, 0 + p.y), ImVec2(705 + p.x, 60 + p.y), ImGui::GetColorU32(colors::lite_color), s.WindowRounding);


        ImGui::GetForegroundDrawList()->AddText(tab_text3, 16 * dpi_scale, ImVec2(10 * dpi_scale + p.x, 580 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "GLOBAL VERSION");
        ImGui::GetForegroundDrawList()->AddText(tab_text3, 16 * dpi_scale, ImVec2(480 * dpi_scale + p.x, 580 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Release by @REALSTARCOOL");
        Gui::tab_alpha = ImClamp(Gui::tab_alpha + (7.f * ImGui::GetIO().DeltaTime * (Gui::tabs == Gui::active_tab ? 1.f : -1.f)), 0.f, 1.f);
        Gui::tab_add = ImClamp(Gui::tab_add + (std::round(50.f) * ImGui::GetIO().DeltaTime * (Gui::tabs == Gui::active_tab ? 1.f : -1.f)), 0.f, 1.f);

        if (Gui::tab_alpha == 0.f && Gui::tab_add == 0.f) Gui::active_tab = Gui::tabs;


        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, Gui::tab_alpha * s.Alpha);

        ImGui::SetCursorPos(ImVec2(152 * dpi_scale, 22 * dpi_scale));

        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
        ImGui::BeginChild("General", ImVec2(520 * dpi_scale, 550 * dpi_scale), false);
        {
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImGui::GetColorU32(colors::lite_color));
            switch (Gui::active_tab)
            {
                //Aimbot
                case 0:
                {

                    ImGui::BeginChildPos("", ImVec2(500 * dpi_scale, 75 * dpi_scale));
                    {
                        ImGui::GetForegroundDrawList()->AddText(tab_text3, 26 * dpi_scale, ImVec2(372 * dpi_scale + p.x, 41 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Aimbot");
                        ImGui::GetForegroundDrawList()->AddText(tab_text3, 16 * dpi_scale, ImVec2(310 * dpi_scale + p.x, 63 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Help you to kill emery more easy");
                    }
                    ImGui::EndChild();
                    ImGui::SetCursorPosY(90 * dpi_scale);
                    ImGui::BeginChildPos("AimBot", ImVec2(245 * dpi_scale, 445 * dpi_scale));
                    {
                        ImGui::SetWindowFontScale(dpi_scale);
                        ImGui::PushItemWidth(150 * dpi_scale);
                        // LEFT COLUMN
                        if (ImGui::Checkbox("Enable Aimbot", &sync_bool["bAIM"])) changed = true;
                        if (ImGui::Checkbox("Visibility Check", &sync_bool["bAIM_CheckVisibility"])) changed = true;
                        if (ImGui::Checkbox("Ignore Knocked", &sync_bool["bAIM_IgnoreKnocked"])) changed = true;
                        if (ImGui::Checkbox("Ignore Bots", &sync_bool["bAIM_IgnoreBots"])) changed = true;
                        if (ImGui::Checkbox("Bullet Track", &sync_bool["bBulletTrack"])) changed = true;


                        ImGui::PopItemWidth();

                    }
                    ImGui::EndChild();
                    ImGui::SetCursorPos(ImVec2(255 * dpi_scale, 90 * dpi_scale));
                    ImGui::BeginChildPos("Misc", ImVec2(245 * dpi_scale, 445 * dpi_scale));
                    {

                        ImGui::SetWindowFontScale(dpi_scale);
                        ImGui::PushItemWidth(150 * dpi_scale);
                        if (ImGui::Checkbox("Draw FOV", &sync_bool["bAIM_DrawFov"])) changed = true;
                        if (ImGui::SliderFloat("FOV Size", &sync_float["fAIM_Fov"], 10.0f, 800.0f, "%.0f")) changed = true;
                        if (ImGui::Combo("Target Bone", &sync_int["iAIM_TargetBone"], targetBone, IM_ARRAYSIZE(targetBone))) changed = true;
                        if (ImGui::Combo("Trigger", &sync_int["iAIM_Trigger"], aimbotTrigger, IM_ARRAYSIZE(aimbotTrigger))) changed = true;
                        if (ImGui::SliderFloat("Smooth", &sync_float["fAIM_SnapStrength"], 0.01f, 1.0f, "%.2f")) changed = true;
                        ImGui::PopItemWidth();
                    }
                    ImGui::EndChild();

                }
                    break;
                    //Visual
                case 2: {
                    ImGui::BeginChildPos("", ImVec2(500 * dpi_scale, 75 * dpi_scale));
                    {
                        ImGui::GetForegroundDrawList()->AddText(tab_text3, 26 * dpi_scale, ImVec2(372 * dpi_scale + p.x, 41 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Visuals");
                        ImGui::GetForegroundDrawList()->AddText(tab_text3, 16 * dpi_scale, ImVec2(325 * dpi_scale + p.x, 63 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Painting on Object Overlay");
                    }
                    ImGui::EndChild();
                    ImGui::SetCursorPosY(90 * dpi_scale);
                    ImGui::BeginChildPos("Esp", ImVec2(245 * dpi_scale, 445 * dpi_scale));
                    {
                        ImGui::SetWindowFontScale(dpi_scale);
                        ImGui::PushItemWidth(150 * dpi_scale);
                         if (ImGui::Checkbox("Enable ESP", &sync_bool["bESP"])) changed = true;
                         if (ImGui::Checkbox("Esp Box", &sync_bool["bESP_Box"])) changed = true;
                         if (ImGui::Checkbox("Esp Bone", &sync_bool["bESP_Skeleton"])) changed = true;
                         if (ImGui::Checkbox("Esp Line", &sync_bool["bESP_Line"])) changed = true;
                         if (ImGui::Checkbox("Esp Bot Line", &sync_bool["bESP_LineBots"])) changed = true;
                         if (ImGui::Checkbox("Esp Name", &sync_bool["bESP_Name"])) changed = true;
                         if (ImGui::Checkbox("Esp Health", &sync_bool["bESP_Health"])) changed = true;
                         if (ImGui::Checkbox("Esp Distance", &sync_bool["bESP_Distance"])) changed = true;
                         if (ImGui::Checkbox("Esp Team ID", &sync_bool["bESP_TeamID"])) changed = true;

                        ImGui::PopItemWidth();


                    }
                    ImGui::EndChild();
                    ImGui::SetCursorPos(ImVec2(255 * dpi_scale, 90 * dpi_scale));
                    ImGui::BeginChildPos("Color", ImVec2(245 * dpi_scale, 445 * dpi_scale));
                    {
                        ImGui::SetWindowFontScale(dpi_scale);
                        ImGui::PushItemWidth(150 * dpi_scale);
                        if (ImGui::ColorEdit4("Box Color", colBox, ImGuiColorEditFlags_NoInputs)) {
                            esp_colors["cESP_Box"] = ImColor(colBox[0], colBox[1], colBox[2], colBox[3]);
                            esp_colors["cESP_BoxHidden"] = ImColor(colBox[0], colBox[1], colBox[2], colBox[3] * 0.6f);
                        }
                        if (ImGui::ColorEdit4("Bone Color", colSkeleton, ImGuiColorEditFlags_NoInputs)) {
                            esp_colors["cESP_Skeleton"] = ImColor(colSkeleton[0], colSkeleton[1], colSkeleton[2], colSkeleton[3]);
                            esp_colors["cESP_SkeletonHidden"] = ImColor(colSkeleton[0], colSkeleton[1], colSkeleton[2], colSkeleton[3] * 0.6f);
                        }
                        if (ImGui::ColorEdit4("Line Color", colLine, ImGuiColorEditFlags_NoInputs)) {
                            esp_colors["cESP_Line"] = ImColor(colLine[0], colLine[1], colLine[2], colLine[3]);
                            esp_colors["cESP_LineHidden"] = ImColor(colLine[0], colLine[1], colLine[2], colLine[3] * 0.6f);
                        }
                        if (ImGui::ColorEdit4("Bot Line", colLineBot, ImGuiColorEditFlags_NoInputs)) {
                            esp_colors["cESP_LineBots"] = ImColor(colLineBot[0], colLineBot[1], colLineBot[2], colLineBot[3]);
                            esp_colors["cESP_LineBotsHidden"] = ImColor(colLineBot[0], colLineBot[1], colLineBot[2], colLineBot[3] * 0.6f);
                        }

                        ImGui::Spacing(); ImGui::Separator();
                        if (ImGui::Combo("Line Pos", &sync_int["iESP_Point"], espPoint, IM_ARRAYSIZE(espPoint))) changed = true;
                        if (ImGui::SliderFloat("Thickness", &sync_float["fESP_LineThickness"], -2.0f, 5.0f, "%.1f")) changed = true;
                        ImGui::PopItemWidth();
                    }
                    ImGui::EndChild();
                }
                    break;
                //Misc
                case 3: {
                    ImGui::BeginChildPos("", ImVec2(500 * dpi_scale, 75 * dpi_scale));
                    {
                        ImGui::GetForegroundDrawList()->AddText(tab_text3, 26 * dpi_scale, ImVec2(350 * dpi_scale + p.x, 41 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Miscellaneous");
                        ImGui::GetForegroundDrawList()->AddText(tab_text3, 16 * dpi_scale, ImVec2(305 * dpi_scale + p.x, 63 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Modify menu games and other functions");
                    }
                    ImGui::EndChild();
                    ImGui::SetCursorPosY(90 * dpi_scale);
                    ImGui::BeginChildPos("Misc", ImVec2(500 * dpi_scale, 445 * dpi_scale));
                    {
                        ImGui::SetWindowFontScale(dpi_scale);

                        ImGui::Columns(2, nullptr, false);
                        if (ImGui::Checkbox("X-Ray", &sync_bool["bXray"])) changed = true;
                        if (ImGui::Checkbox("Speed Hack", &sync_bool["bSpeed"])) changed = true;
                        if (ImGui::SliderFloat("Multiplier", &sync_float["fSpeed"], 1.0f, 20.0f, "%.1fx")) changed = true;

                        ImGui::NextColumn();
                        if (ImGui::Checkbox("No Recoil", &sync_bool["bNoRecoil"])) changed = true;
                        if (ImGui::Checkbox("No Spread", &sync_bool["bNoSpread"])) changed = true;
                        if (ImGui::Checkbox("Skin Hack", &sync_bool["bSkinHack"])) changed = true;


                    }
                    ImGui::EndChild();
                }
                    break;
            }
            ImGui::PopStyleColor(1);

            ImGui::Spacing();

            ImGui::EndChild();

            ImGui::PopStyleColor(1);
        }
        //if (animated_background)
        //Particles();
        ImGui::PopStyleVar(1);

    }
    ImGui::End();

    if (changed) {
        sync_with_py();
    }

    // Move sync outside to ensure Python always gets screen size
    static float last_w = 0, last_h = 0;
    if (last_w != ImGui::GetIO().DisplaySize.x || last_h != ImGui::GetIO().DisplaySize.y) {
        sync_float["fWidth"] = ImGui::GetIO().DisplaySize.x;
        sync_float["fHeight"] = ImGui::GetIO().DisplaySize.y;
        sync_with_py();
        last_w = sync_float["fWidth"];
        last_h = sync_float["fHeight"];
    }
}

void Menu::draw_esp() {
	if (!sync_bool["bESP"]) return;

	ImDrawList* draw = ImGui::GetForegroundDrawList();
	float Width = ImGui::GetIO().DisplaySize.x;
	float Height = ImGui::GetIO().DisplaySize.y;

	auto all_entities = get_entities();
	if (all_entities.empty()) return;

	std::vector<Entity> valid_entities = all_entities;

	// Sort by distance (Z axis of head)
	std::sort(valid_entities.begin(), valid_entities.end(),
		[](const Entity& a, const Entity& b) {
			float za = a.bones.count("head") ? a.bones.at("head")[2] : 0.0f;
			float zb = b.bones.count("head") ? b.bones.at("head")[2] : 0.0f;
			return za < zb;
		}
	);

	int max_entities = 20;
	if (valid_entities.size() > max_entities)
		valid_entities.resize(max_entities);

	int players = 0, bots = 0;
	for (const Entity& e : valid_entities) {
		if (!e.bones.count("head") || !e.bones.count("spine")) continue;
		if (e.is_bot) bots++; else players++;

		ImVec2 From;
		switch (sync_int["iESP_Point"]) {
		case 0: From = ImVec2(Width / 2, Height); break;
		case 1: From = ImVec2(Width / 2, Height / 2); break;
		case 2: From = ImVec2(Width / 2, 0); break;
		default: From = ImVec2(Width / 2, Height); break;
		}

		auto thickness = sync_float["fESP_LineThickness"];

		// --- SKELETON ---
		if (sync_bool["bESP_Skeleton"]) {
			auto head = ToImVec2(e.bones.at("head"));
			auto spine = ToImVec2(e.bones.at("spine"));
			auto limbs_r_upperarm = ToImVec2(e.bones.at("limbs_r_upperarm"));
			auto limbs_r_forearm = ToImVec2(e.bones.at("limbs_r_forearm"));
			auto limbs_r_hand = ToImVec2(e.bones.at("limbs_r_hand"));
			auto limbs_r_thigh = ToImVec2(e.bones.at("limbs_r_thigh"));
			auto limbs_r_calf = ToImVec2(e.bones.at("limbs_r_calf"));
			auto limbs_r_foot = ToImVec2(e.bones.at("limbs_r_foot"));
			auto limbs_l_upperarm = ToImVec2(e.bones.at("limbs_l_upperarm"));
			auto limbs_l_forearm = ToImVec2(e.bones.at("limbs_l_forearm"));
			auto limbs_l_hand = ToImVec2(e.bones.at("limbs_l_hand"));
			auto limbs_l_thigh = ToImVec2(e.bones.at("limbs_l_thigh"));
			auto limbs_l_calf = ToImVec2(e.bones.at("limbs_l_calf"));
			auto limbs_l_foot = ToImVec2(e.bones.at("limbs_l_foot"));
			auto limbs_r_toe = ToImVec2(e.bones.at("limbs_r_toe"));
			auto limbs_l_toe = ToImVec2(e.bones.at("limbs_l_toe"));
			auto chest = ImVec2((limbs_r_upperarm.x + limbs_l_upperarm.x) / 2, (limbs_r_upperarm.y + limbs_l_upperarm.y) / 2);

			auto linecolor = e.is_visible ? esp_colors["cESP_Skeleton"] : esp_colors["cESP_SkeletonHidden"];

			// Head Circle
			float head_radius = fabsf(limbs_r_upperarm.x - limbs_l_upperarm.x) / 3.0f;
			if (head_radius < 2.0f || head_radius > 20.0f) head_radius = 5.0f;
			draw->AddCircle(head, head_radius, linecolor, 12, thickness);

			draw->AddLine(head, chest, linecolor, thickness);
			draw->AddLine(chest, spine, linecolor, thickness);
			draw->AddLine(chest, limbs_r_upperarm, linecolor, thickness);
			draw->AddLine(chest, limbs_l_upperarm, linecolor, thickness);
			draw->AddLine(limbs_r_upperarm, limbs_r_forearm, linecolor, thickness);
			draw->AddLine(limbs_l_upperarm, limbs_l_forearm, linecolor, thickness);
			draw->AddLine(limbs_r_forearm, limbs_r_hand, linecolor, thickness);
			draw->AddLine(limbs_l_forearm, limbs_l_hand, linecolor, thickness);

			// Legs Connection (Hips/Pelvis)
			draw->AddLine(spine, limbs_l_thigh, linecolor, thickness);
			draw->AddLine(spine, limbs_r_thigh, linecolor, thickness);

			draw->AddLine(limbs_l_thigh, limbs_l_calf, linecolor, thickness);
			draw->AddLine(limbs_r_thigh, limbs_r_calf, linecolor, thickness);
			draw->AddLine(limbs_r_calf, limbs_r_foot, linecolor, thickness);
			draw->AddLine(limbs_l_calf, limbs_l_foot, linecolor, thickness);
		}

		ImVec2 headPos = ToImVec2(e.bones.at("head"));

		// --- SNAPLINES ---
		if (e.is_bot) {
			if (sync_bool["bESP_LineBots"]) draw->AddLine(From, headPos, e.is_visible ? esp_colors["cESP_LineBots"] : esp_colors["cESP_LineBotsHidden"], thickness);
		}
		else {
			if (sync_bool["bESP_Line"]) draw->AddLine(From, headPos, e.is_visible ? esp_colors["cESP_Line"] : esp_colors["cESP_LineHidden"], thickness);
		}

		// --- INFO & BOX ---
		if ((sync_bool["bESP_TeamID"] || sync_bool["bESP_Name"] || sync_bool["bESP_Distance"] || sync_bool["bESP_Health"] || sync_bool["bESP_Box"]))
		{
			ImVec2 l = ToImVec2(e.bones.at("limbs_l_calf"));
			ImVec2 r = ToImVec2(e.bones.at("limbs_r_calf"));
			ImVec2 foot = ImVec2((l.x + r.x) / 2, (l.y + r.y) / 2);
			ImVec2 feet = (l.y > r.y) ? l : r;

			float height = fabsf(foot.y - headPos.y) * 2.0f;
			float width = height / 2.0f;

			ImVec2 topLeft(headPos.x - width / 2, headPos.y - height * 0.2f);
			ImVec2 bottomRight(headPos.x + width / 2, topLeft.y + height);

			// --- BOX ---
			if (sync_bool["bESP_Box"]) {
				ImU32 boxColor = e.is_visible ? esp_colors["cESP_Box"] : esp_colors["cESP_BoxHidden"];
				draw->AddRect(topLeft, bottomRight, boxColor, 0.0f, 0, thickness);
			}

			float barWidth = 6.0f;
			float barSpacing = 7.0f;

			// --- DISTANCE ---
			if (sync_bool["bESP_Distance"])
			{
				float boxH = feet.y - headPos.y;
				if (boxH > 0) {
					float distance = 1000.0f / boxH;
					if (distance > 300) distance = 300;

					std::string distanceText = std::to_string((int)distance) + "m";
					ImVec2 textSize = ImGui::CalcTextSize(distanceText.c_str());
					draw->AddText(ImVec2(feet.x - textSize.x / 2, feet.y + 5.0f), ImColor(0, 255, 0, 255), distanceText.c_str());
				}
			}

			// --- HEALTH BAR ---
			if (sync_bool["bESP_Health"])
			{
				float healthPerc = (e.max_health > 0.0f) ? std::clamp(e.is_health / e.max_health, 0.0f, 1.0f) : 0.0f;
				float barH = bottomRight.y - topLeft.y;
				float barX = topLeft.x - barWidth - barSpacing;
				float barY = topLeft.y;

				ImU32 hpColor = e.is_knocked ? ImColor(255, 0, 0, 255) : (healthPerc > 0.5f ? ImColor(0, 255, 0, 255) : ImColor(255, 0, 0, 255));

				draw->AddRectFilled({ barX, barY }, { barX + barWidth, barY + barH }, ImColor(0, 0, 0, 180));
				draw->AddRectFilled({ barX, barY + barH * (1.0f - healthPerc) }, { barX + barWidth, barY + barH }, hpColor);

				// --- ARMOR BAR ---
				float armorPerc = (e.max_armor > 0.0f) ? std::clamp(e.is_armor / e.max_armor, 0.0f, 1.0f) : 0.0f;
				float aBarX = bottomRight.x + barSpacing;
				ImU32 armorColor = armorPerc > 0.7f ? ImColor(255, 255, 0, 255) : (armorPerc > 0.3f ? ImColor(80, 160, 255, 255) : ImColor(255, 0, 0, 255));

				draw->AddRectFilled({ aBarX, barY }, { aBarX + barWidth, barY + barH }, ImColor(0, 0, 0, 180));
				draw->AddRectFilled({ aBarX, barY + barH * (1.0f - armorPerc) }, { aBarX + barWidth, barY + barH }, armorColor);
			}

			// --- NAME & TEAM ---
			if (sync_bool["bESP_TeamID"] || sync_bool["bESP_Name"])
			{
				std::string text;
				if (sync_bool["bESP_TeamID"]) text += std::to_string(e.team_id);
				if (sync_bool["bESP_TeamID"] && sync_bool["bESP_Name"]) text += " | ";
				if (sync_bool["bESP_Name"]) text += e.is_bot ? "BOT" : e.entity_name;

				ImVec2 textSize = ImGui::CalcTextSize(text.c_str());
				draw->AddText(ImVec2(headPos.x - textSize.x / 2.0f, headPos.y - textSize.y - 10.0f), e.is_knocked ? ImColor(255, 0, 0, 255) : ImColor(255, 255, 255, 255), text.c_str());
			}
		}

		// --- DANGER CIRCLE ---
		if (sync_bool["bESP_DangerCircle"] && e.is_visible) {
			draw->AddCircle(headPos, 30.0f, ImColor(255, 0, 0, 180), 32, 2.0f);
			draw->AddText(ImVec2(headPos.x - 20, headPos.y + 25), ImColor(255, 0, 0, 255), "DANGER!");
		}
	}

	// --- PLAYER/BOT COUNT ---
	if (sync_bool["bESP_Count"]) {
		float glWidth = Width;
		if (players + bots == 0) {
			draw->AddRectFilled({ glWidth / 2 - 67.5f, 35 }, { glWidth / 2 + 60, 75 }, ImColor(0, 0, 0, 120), 20);
			std::string txt = "CLEAR";
			ImVec2 size = ImGui::CalcTextSize(txt.c_str());
			draw->AddText(NULL, 35, { glWidth / 2 - size.x / 2 - 6, 35 + (40 - size.y) / 2 }, ImColor(255, 255, 255), txt.c_str());
		}
		else {
			draw->AddRectFilled({ glWidth / 2 - 69, 35 }, { glWidth / 2 + 60, 75 }, ImColor(0, 0, 0, 120), 20);
			ImVec2 boxPlayerMin = ImVec2(glWidth / 2 - 60, 40);
			ImVec2 boxPlayerMax = ImVec2(glWidth / 2 - 8, 70);
			ImVec2 boxBotMin = ImVec2(glWidth / 2 + 0, 40);
			ImVec2 boxBotMax = ImVec2(glWidth / 2 + 50, 70);
			draw->AddRectFilled(boxPlayerMin, boxPlayerMax, ImColor(255, 0, 0, 200), 20);
			draw->AddRectFilled(boxBotMin, boxBotMax, ImColor(0, 255, 0, 200), 20);
			std::string P = std::to_string(players);
			std::string B = std::to_string(bots);
			ImVec2 pSize = ImGui::CalcTextSize(P.c_str());
			ImVec2 bSize = ImGui::CalcTextSize(B.c_str());
			float pCenterX = (boxPlayerMin.x + boxPlayerMax.x) / 2;
			float bCenterX = (boxBotMin.x + boxBotMax.x) / 2;
			float pCenterY = (boxPlayerMin.y + boxPlayerMax.y) / 2 - 2;
			float bCenterY = (boxBotMin.y + boxBotMax.y) / 2 - 2;
			draw->AddText(NULL, 35, { pCenterX - pSize.x / 2 - 3, pCenterY - pSize.y / 2 }, ImColor(255, 255, 255), P.c_str());
			draw->AddText(NULL, 35, { bCenterX - bSize.x / 2 - 3, bCenterY - bSize.y / 2 }, ImColor(255, 255, 255), B.c_str());
		}
	}

	if (sync_bool["bAIM"] && aim_target_valid && aim_target_visible) {
		draw->AddLine(ImVec2(Width * 0.5f, Height * 0.5f), ImVec2(aim_target_x, aim_target_y), ImColor(255, 255, 0, 255), 1.5f);
	}

	if (sync_bool["bAIM_DrawFov"]) {
		if (!sync_bool["bAIM_NoTargetHideFov"] || (players || bots)) {
			draw->AddCircle(ImVec2(Width / 2, Height / 2), sync_float["fAIM_Fov"], ImColor(255, 0, 0, 200), 64, 1.0f);
		}
	}
}
