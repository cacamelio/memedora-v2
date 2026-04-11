#include "UI.h"

#include "../ImGui/imgui.h"
#include "../ImGui/backends/imgui_impl_win32.h"
#include "../ImGui/backends/imgui_impl_dx9.h"
#include "../ImGui/imgui_internal.h"
#include <d3d9.h>
#include <tchar.h>

#include "../ImGui/imgui_settings.h"

#include "../securitysolutions/xor.hpp"

#include "logo.h"
#include "mulish_font.h"
#include "icons.h"
#include "hashes.hpp"
#include "fontawesome.hpp"

#include "../SDK/Interfaces.h"
#include "../SDK/Misc/xorstr.h"
#include "../SDK/Globals.h"
#include "../Utils/Console.h"
#include "../Features/RageBot/Ragebot.h"
#include "blur/blur.hpp"

CMenu* Menu = new CMenu;

struct keybind_element
{
    keybind_element(CKeyBind* a, std::string text)
        : item(a), text(text) {};

    CKeyBind* item;
    std::string text;
    int mode; // 0 = hold 1 = toggle 2 = always on
};

std::vector<keybind_element> keybind_items;

namespace font {
    ImFont* general = nullptr;
    ImFont* tab = nullptr;
    ImFont* watermark = nullptr;
    ImFont* fontawesome = nullptr;
    ImFont* fontawesomeButBigger = nullptr;
    ImFont* CalibriBold = nullptr;
}

static ImGuiIO* im_io;

std::string GetTempDirectory() {
    char tempPath[MAX_PATH];
    GetTempPathA(MAX_PATH, tempPath);
    return std::string(tempPath);
}


void CMenu::Setup() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    im_io = &ImGui::GetIO();

    ImFontConfig cfg;

    font::general = im_io->Fonts->AddFontFromMemoryTTF(mulish, sizeof(mulish), 17.f, &cfg, im_io->Fonts->GetGlyphRangesCyrillic());
    font::tab = im_io->Fonts->AddFontFromMemoryTTF(mulish, sizeof(mulish), 15.f, &cfg, im_io->Fonts->GetGlyphRangesCyrillic());
    font::watermark = im_io->Fonts->AddFontFromFileTTF(("c:\\Windows\\Fonts\\tahoma.ttf"), 15.0f, &cfg, im_io->Fonts->GetGlyphRangesCyrillic());


    static const ImWchar icon_ranges[] = { ICON_MIN_FA, ICON_MAX_FA, 0 };
    ImFontConfig icons_config;
    icons_config.MergeMode = true;
    icons_config.PixelSnapH = true;
    font::fontawesome = im_io->Fonts->AddFontFromMemoryTTF(&font_awesome_binary, sizeof font_awesome_binary, 13, &icons_config, icon_ranges);
    font::fontawesomeButBigger = im_io->Fonts->AddFontFromMemoryTTF(&font_awesome_binary, sizeof font_awesome_binary, 30, &icons_config, icon_ranges);
    font::CalibriBold = im_io->Fonts->AddFontFromMemoryTTF(CalibriBoldFont, sizeof(CalibriBoldFont), 30.f, &cfg, im_io->Fonts->GetGlyphRangesCyrillic());
    //C:\\Windows\\Fonts\\Calibri.ttf"
    im_io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    im_io->ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    blur::device = Render->device;

    ImGui::StyleColorsDark();

    D3DDEVICE_CREATION_PARAMETERS creationParameters = { };
    if (FAILED(DirectXDevice->GetCreationParameters(&creationParameters)))
        return;

    // store window pointer
    HWND hWindow = creationParameters.hFocusWindow;
    if (hWindow == nullptr)
        return;

    ImGui_ImplWin32_Init(hWindow);
    ImGui_ImplDX9_Init(DirectXDevice);

    pic::logo = Render->LoadImageFromMemory(ui_logo, sizeof(ui_logo), Vector2(80, 84));
    pic::tab::aimbot = Render->LoadImageFromMemory(aimbot, sizeof(aimbot), Vector2(20.f, 20.f));
    pic::tab::antiaim = Render->LoadImageFromMemory(anti_aimbot, sizeof(anti_aimbot), Vector2(20.f, 20.f));
    pic::tab::visuals = Render->LoadImageFromMemory(visuals, sizeof(visuals), Vector2(20.f, 20.f));
    pic::tab::misc = Render->LoadImageFromMemory(misc, sizeof(misc), Vector2(20.f, 20.f));
    pic::tab::players = Render->LoadImageFromMemory(players, sizeof(players), Vector2(20.f, 20.f));
    pic::tab::skins = Render->LoadImageFromMemory(skins, sizeof(skins), Vector2(20.f, 20.f));
    pic::tab::configs = Render->LoadImageFromMemory(configs, sizeof(configs), Vector2(20.f, 20.f));
    pic::tab::scripts = Render->LoadImageFromMemory(scripts, sizeof(scripts), Vector2(20.f, 20.f));

    D3DXCreateTextureFromFileExA(Render->device, (GetTempDirectory() + "profile.png").c_str(), 42, 42, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &pic::profilepic);

    m_WindowSize = ImVec2(520, 520);
    m_ItemSpacing = ImVec2(24, 12);

    SetupUI();

    m_bIsInitialized = true;
    LOGGER_IDS = 0;
}

void CMenu::Release() {
    ImGui_ImplDX9_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::Shutdown();
}

void DrawLogs();
void DrawBomb();
//void CMenu::Draw() {
//    ImGui_ImplDX9_NewFrame();
//    ImGui_ImplWin32_NewFrame();
//    ImGui::NewFrame();
//
//    static bool insert_pressed = false;
//
//    StartUpAnimation(false);
//
//    if (GetAsyncKeyState(VK_INSERT) & 0x8000 || GetAsyncKeyState(VK_DELETE) & 0x8000) {
//        if (!insert_pressed) {
//            m_bMenuOpened = !m_bMenuOpened;
//            insert_pressed = true;
//            if (m_bMenuOpened)
//                Ragebot->UpdateUI();
//        }
//    }
//    else {
//        insert_pressed = false;
//    }
//
//    SetColors();
//
//
//    if (m_bMenuOpened) menu_alpha = ImLerp(menu_alpha, 1.0f, ImGui::GetIO().DeltaTime * 6.0f); else menu_alpha = ImLerp(menu_alpha, 0.0f, ImGui::GetIO().DeltaTime * 6.0f);
//
//    DrawWatermark();
//    DrawKeybinds();
//    DrawIndicators();
//    DrawBomb();
//
//    DrawLogs();
//
//    if (menu_alpha > 0.1f) {
//        ImGui::GetStyle().ItemSpacing = ImVec2(24, 0);
//        ImGui::GetStyle().WindowPadding = ImVec2(0, 0);
//        ImGui::GetStyle().ScrollbarSize = 1.f;
//
//        ImGui::SetNextWindowSize(m_WindowSize);
//
//        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, menu_alpha);
//
//        ImGui::Begin("MENU", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoResize);
//        {
//            const ImVec2& window_pos = ImGui::GetWindowPos();
//            const ImVec2& window_size = ImGui::GetContentRegionMax();
//            const ImVec2& item_spacing = ImGui::GetStyle().ItemSpacing;
//
//            m_WindowSize = window_size;
//            m_ItemSpacing = item_spacing;
//
//            ImGui::GetBackgroundDrawList()->AddRectFilled(window_pos + ImVec2(55, 1), window_pos + ImVec2(window_size - ImVec2(0, 1)), ImGui::GetColorU32(c::background::bg), c::background::rounding, ImDrawFlags_RoundCornersRight);
//
//            ImGui::GetWindowDrawList()->AddRectFilled(window_pos + ImVec2(1, 1), window_pos + ImVec2(55, window_size.y - 1), ImGui::GetColorU32(c::child::bg), c::child::rounding, ImDrawFlags_RoundCornersLeft);
//
//            static int tabs = 1;
//            ImGui::SetCursorPos({ 9,65 });
//            ImGui::BeginGroup();
//            {
//                for (int i = 0; i < m_Tabs.size(); i++) {
//                    CMenuTab* tab = m_Tabs[i];
//
//                    if (tab->name == "UserPicture") {
//                        if (i != m_Tabs.size() - 1) {
//                            CMenuTab* userPictureTab = tab;
//                            m_Tabs.erase(m_Tabs.begin() + i);
//                            m_Tabs.push_back(userPictureTab);
//                        }
//                        break;
//                    }
//                }
//
//                for (int i = 0; i < m_Tabs.size(); i++) {
//                    CMenuTab* tab = m_Tabs[i];
//
//                    if (tab->name == "Logo" || tab->name == "UserPicture")
//                    {
//
//                        if (tab->name == "UserPicture")
//                        {
//                            D3DSURFACE_DESC desc;
//                            HRESULT hr = pic::profilepic->GetLevelDesc(0, &desc);
//                            //HRESULT hr = NULL;
//
//                            ImVec2 image_min = window_pos + ImVec2(54 / 2 - desc.Width / 2, window_size.y - desc.Height - 15);
//                            ImVec2 image_max = window_pos + ImVec2(54 / 2 + desc.Width / 2, window_size.y - 15);
//                            ImVec2 image_size = image_max - image_min;
//
//                            ImGui::SetCursorScreenPos(image_min);
//                            ImGui::InvisibleButton("image_button", image_size);
//
//                            bool isHovered = ImGui::IsItemHovered();
//                            bool isSelected = (tabs == i);
//
//                            static float radius = 0;
//                            radius = ImLerp(radius, isSelected ? 17.f : isHovered ? 15.f : 0.f, ImGui::GetIO().DeltaTime * 6.f); // Adjust radius to make the circle slightly larger than the image
//                            static ImVec4 color = ImVec4(c::accent);
//                            color = ImLerp(color, isSelected ? ImVec4(ImColor(0, 0, 0, 200)) : isHovered ? ImVec4(ImColor(0, 0, 0, 150)) : ImVec4(ImColor(0, 0, 0, 0)), ImGui::GetIO().DeltaTime * 6.f);
//
//                            if (isHovered || isSelected) {
//                                ImGui::GetWindowDrawList()->AddImageRounded(pic::profilepic, image_min + ImVec2(1, 0), image_max + ImVec2(1, 0), ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(color), 100);
//                            }
//                            ImGui::GetWindowDrawList()->AddImageRounded(pic::profilepic, image_min + ImVec2(1, 0), image_max + ImVec2(1, 0), ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(ImVec4(ImColor(255, 255, 255, 255))), 100);
//
//
//                            if (ImGui::IsItemClicked())
//                            {
//                                tabs = i;
//                            }
//
//                            //ImGui::SetCursorScreenPos({ 9,65 });
//                        }
//
//
//                        if (tab->name == "Logo")
//                        {
//                            ImVec2 image_min = window_pos + ImVec2(55 / 2 - 45 / 2, 10);
//                            ImVec2 image_max = window_pos + ImVec2(55 / 2 + 45 / 2, 55);
//                            ImVec2 image_size = image_max - image_min;
//
//                            ImVec2 mouse_pos = ImGui::GetMousePos();
//
//                            bool isHovered = (mouse_pos.x >= image_min.x && mouse_pos.x <= image_max.x &&
//                                mouse_pos.y >= image_min.y && mouse_pos.y <= image_max.y);
//                            bool isClicked = isHovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left);
//                            bool isSelected = (tabs == i);
//                            static float radius = 0;
//                            radius = ImLerp(radius, isSelected ? 17.f : isHovered ? 15.f : 0.f, ImGui::GetIO().DeltaTime * 6.f); // Adjust radius to make the circle slightly larger than the image
//                            static ImVec4 color = ImVec4(c::accent);
//                            color = ImLerp(color, isSelected ? ImVec4(ImColor(0, 0, 0, 200)) : isHovered ? ImVec4(ImColor(0, 0, 0, 150)) : ImVec4(ImColor(0, 0, 0, 0)), ImGui::GetIO().DeltaTime * 6.f);
//
//                            if (isHovered || isSelected) {
//                                ImVec2 circle_center = (image_min + image_max) * 0.5f;
//                                ImGui::GetWindowDrawList()->AddImage(pic::logo.texture, image_min + ImVec2(2, 2), image_max + ImVec2(2, 2), ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(color));
//                            }
//
//                            ImGui::GetWindowDrawList()->AddImage(pic::logo.texture, image_min, image_max, ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(c::accent));
//
//                            if (isClicked)
//                            {
//                                tabs = i;
//                            }
//                        }
//                    }
//                    else if (ImGui::Tab(i == tabs, tab->icon, tab->name.c_str(), ImVec2(36, 36), tab->icon_size))
//                        tabs = i;
//                }
//            }
//            ImGui::EndGroup();
//
//            static float tab_alpha = 0.f;
//            static float tab_add;
//            static int active_tab = 0;
//
//            tab_alpha = ImClamp(tab_alpha + (4.f * ImGui::GetIO().DeltaTime * (tabs == active_tab ? 1.f : -1.f)), 0.f, 1.f);
//            if (tab_alpha == 0.f && tab_add == 0.f)
//                active_tab = tabs;
//
//            ImGui::PushStyleVar(ImGuiStyleVar_Alpha, tab_alpha * ImGui::GetStyle().Alpha);
//
//            for (auto group : m_Tabs[active_tab]->groupboxes) {
//                group->Render();
//            }
//
//            ImGui::PopStyleVar();
//
//        }
//        ImGui::End();
//
//        ImGui::PopStyleVar();
//    }
//
//    ImGui::Render();
//
//    ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
//}

void CMenu::Draw() {
    ImGui_ImplDX9_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    static bool insert_pressed = false;

    StartUpAnimation(false);

    if (GetAsyncKeyState(VK_INSERT) & 0x8000 || GetAsyncKeyState(VK_DELETE) & 0x8000) {
        if (!insert_pressed) {
            m_bMenuOpened = !m_bMenuOpened;
            insert_pressed = true;
            if (m_bMenuOpened)
                Ragebot->UpdateUI();
        }
    }
    else {
        insert_pressed = false;
    }

    SetColors();


    if (m_bMenuOpened) menu_alpha = ImLerp(menu_alpha, 1.0f, ImGui::GetIO().DeltaTime * 6.0f); else menu_alpha = ImLerp(menu_alpha, 0.0f, ImGui::GetIO().DeltaTime * 6.0f);

    DrawWatermark();
    DrawKeybinds();
    DrawIndicators();
    DrawBomb();

    DrawLogs();

    if (menu_alpha > 0.1f) {
        ImGui::GetStyle().ItemSpacing = ImVec2(24, 0);
        ImGui::GetStyle().WindowPadding = ImVec2(0, 0);
        ImGui::GetStyle().ScrollbarSize = 1.f;

        ImGui::SetNextWindowSize(m_WindowSize);

        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, menu_alpha);

        ImGui::Begin("MENU", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoResize);
        {
            const ImVec2& window_pos = ImGui::GetWindowPos();
            const ImVec2& window_size = ImGui::GetContentRegionMax();
            const ImVec2& item_spacing = ImGui::GetStyle().ItemSpacing;

            m_WindowSize = window_size;
            m_ItemSpacing = item_spacing;

            ImGui::GetBackgroundDrawList()->AddRectFilled(window_pos + ImVec2(55, 1), window_pos + ImVec2(window_size - ImVec2(0, 1)), ImGui::GetColorU32(c::background::bg), c::background::rounding, ImDrawFlags_RoundCornersRight);

            ImGui::GetWindowDrawList()->AddRectFilled(window_pos + ImVec2(1, 1), window_pos + ImVec2(55, window_size.y - 1), ImGui::GetColorU32(c::child::bg), c::child::rounding, ImDrawFlags_RoundCornersLeft);

            static int tabs = 1;
            ImGui::SetCursorPos({ 9,65 });
            ImGui::BeginGroup();
            {
                for (int i = 0; i < m_Tabs.size(); i++) {
                    CMenuTab* tab = m_Tabs[i];

                    if (tab->name == "UserPicture") {
                        if (i != m_Tabs.size() - 1) {
                            CMenuTab* userPictureTab = tab;
                            m_Tabs.erase(m_Tabs.begin() + i);
                            m_Tabs.push_back(userPictureTab);
                        }
                        break;
                    }
                }

                for (int i = 0; i < m_Tabs.size(); i++) {
                    CMenuTab* tab = m_Tabs[i];

                    if (tab->name == "Logo" || tab->name == "UserPicture")
                    {

                        if (tab->name == "UserPicture")
                        {
                            ImVec2 image_size(42, 42); 
                            if (pic::profilepic) {
                                D3DSURFACE_DESC desc;
                                if (SUCCEEDED(pic::profilepic->GetLevelDesc(0, &desc))) {
                                    image_size.x = desc.Width;
                                    image_size.y = desc.Height;
                                }
                            }

                            ImVec2 image_min = window_pos + ImVec2(54 / 2 - image_size.x / 2, window_size.y - image_size.y - 15);
                            ImVec2 image_max = window_pos + ImVec2(54 / 2 + image_size.x / 2, window_size.y - 15);

                            ImGui::SetCursorScreenPos(image_min);
                            ImGui::InvisibleButton("image_button", image_size);

                            bool isHovered = ImGui::IsItemHovered();
                            bool isSelected = (tabs == i);

                            static float radius = 0;
                            radius = ImLerp(radius, isSelected ? 17.f : isHovered ? 15.f : 0.f, ImGui::GetIO().DeltaTime * 6.f);
                            static ImVec4 color = ImVec4(c::accent);
                            color = ImLerp(color, isSelected ? ImVec4(ImColor(0, 0, 0, 200)) : isHovered ? ImVec4(ImColor(0, 0, 0, 150)) : ImVec4(ImColor(0, 0, 0, 0)), ImGui::GetIO().DeltaTime * 6.f);

                            if (pic::profilepic) {
                                if (isHovered || isSelected) {
                                    ImGui::GetWindowDrawList()->AddImageRounded(pic::profilepic, image_min + ImVec2(1, 0), image_max + ImVec2(1, 0), ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(color), 100);
                                }
                                ImGui::GetWindowDrawList()->AddImageRounded(pic::profilepic, image_min + ImVec2(1, 0), image_max + ImVec2(1, 0), ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(ImVec4(ImColor(255, 255, 255, 255))), 100);
                            }
                            else {
                                if (isHovered || isSelected) {
                                    ImGui::GetWindowDrawList()->AddCircleFilled(image_min + image_size * 0.5f, image_size.x * 0.5f, ImGui::GetColorU32(color), 100);
                                }
                                ImGui::GetWindowDrawList()->AddCircleFilled(image_min + image_size * 0.5f, image_size.x * 0.5f, ImGui::GetColorU32(ImVec4(ImColor(100, 100, 100, 255))), 100);
                            }

                            if (ImGui::IsItemClicked())
                            {
                                tabs = i;
                            }
                        }

                        if (tab->name == "Logo")
                        {
                            ImVec2 image_min = window_pos + ImVec2(55 / 2 - 45 / 2, 10);
                            ImVec2 image_max = window_pos + ImVec2(55 / 2 + 45 / 2, 55);
                            ImVec2 image_size = image_max - image_min;

                            ImVec2 mouse_pos = ImGui::GetMousePos();

                            bool isHovered = (mouse_pos.x >= image_min.x && mouse_pos.x <= image_max.x &&
                                mouse_pos.y >= image_min.y && mouse_pos.y <= image_max.y);
                            bool isClicked = isHovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left);
                            bool isSelected = (tabs == i);
                            static float radius = 0;
                            radius = ImLerp(radius, isSelected ? 17.f : isHovered ? 15.f : 0.f, ImGui::GetIO().DeltaTime * 6.f); // Adjust radius to make the circle slightly larger than the image
                            static ImVec4 color = ImVec4(c::accent);
                            color = ImLerp(color, isSelected ? ImVec4(ImColor(0, 0, 0, 200)) : isHovered ? ImVec4(ImColor(0, 0, 0, 150)) : ImVec4(ImColor(0, 0, 0, 0)), ImGui::GetIO().DeltaTime * 6.f);

                            if (isHovered || isSelected) {
                                ImVec2 circle_center = (image_min + image_max) * 0.5f;
                                ImGui::GetWindowDrawList()->AddImage(pic::logo.texture, image_min + ImVec2(2, 2), image_max + ImVec2(2, 2), ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(color));
                            }

                            ImGui::GetWindowDrawList()->AddImage(pic::logo.texture, image_min, image_max, ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(c::accent));

                            if (isClicked)
                            {
                                tabs = i;
                            }
                        }
                    }
                    else if (ImGui::Tab(i == tabs, tab->icon, tab->name.c_str(), ImVec2(36, 36), tab->icon_size))
                        tabs = i;
                }
            }
            ImGui::EndGroup();

            static float tab_alpha = 0.f;
            static float tab_add;
            static int active_tab = 0;

            tab_alpha = ImClamp(tab_alpha + (4.f * ImGui::GetIO().DeltaTime * (tabs == active_tab ? 1.f : -1.f)), 0.f, 1.f);
            if (tab_alpha == 0.f && tab_add == 0.f)
                active_tab = tabs;

            ImGui::PushStyleVar(ImGuiStyleVar_Alpha, tab_alpha * ImGui::GetStyle().Alpha);

            for (auto group : m_Tabs[active_tab]->groupboxes) {
                group->Render();
            }

            ImGui::PopStyleVar();

        }
        ImGui::End();

        ImGui::PopStyleVar();
    }

    ImGui::Render();

    ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
}

void CircularProgressBar(float radius, const ImVec2& pos, float thickness, float progress, float alpha) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 center = ImVec2(pos.x + radius, pos.y + radius);
    draw_list->AddCircle(center, radius, IM_COL32(65, 65, 65, alpha * 255), 100, thickness);
    progress = progress < 0.0f ? 0.0f : (progress > 1.0f ? 1.0f : progress);
    float start_angle = -IM_PI / 2;
    float end_angle = start_angle + progress * 2.0f * IM_PI;
    draw_list->PathArcTo(center, radius, start_angle, end_angle, 100);
    draw_list->PathStroke(ImColor(c::accent.x, c::accent.y, c::accent.z, alpha), false, thickness);
}

void DrawBomb()
{
    bool bomb_planted = true;
    static float bomb_alpha = 0.f;
    std::string time = "35s";
    std::string site = "A";

    bomb_alpha = ImLerp(bomb_alpha, bomb_planted ? 1.0f : Menu->IsOpened() ? 1.0f : 0.0f, ImGui::GetIO().DeltaTime * 12.0f);

    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, bomb_alpha);

    ImGui::SetNextWindowSize({ 150,50 });
    ImGui::Begin("Bomb", 0, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoDecoration);
    {
        ImVec2 bb_min = ImGui::GetWindowPos();
        ImVec2 bb_max = ImGui::GetWindowPos() + ImGui::GetWindowSize();
        ImVec2 bb_size = ImGui::GetWindowSize();

        ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
        draw_list->PushClipRect(bb_min, bb_max + ImVec2(0, 8), true);
        draw_blur(draw_list);

        draw_list->AddRectFilled(bb_min, bb_max, ImColor(37, 37, 37, int(bomb_alpha * 255 / 1.1)), 5);

        draw_list->AddCircleFilled(bb_min + ImVec2(bb_size.x - 64 - ImGui::CalcTextSize(site.c_str()).x / 2, bb_size.y / 2 - ImGui::CalcTextSize(site.c_str()).y / 2 - 4), 10, ImColor(255, 0, 0, int(bomb_alpha * 50)));
        draw_list->AddCircleFilled(bb_min + ImVec2(bb_size.x - 64 - ImGui::CalcTextSize(site.c_str()).x / 2, bb_size.y / 2 - ImGui::CalcTextSize(site.c_str()).y / 2 - 4), 5, ImColor(255, 0, 0, int(bomb_alpha * 65)));
        draw_list->AddText(font::general, 20, bb_min + ImVec2(bb_size.x - 70 - ImGui::CalcTextSize(site.c_str()).x / 2, bb_size.y / 2 - ImGui::CalcTextSize(site.c_str()).y / 2 - 15), ImColor(255, 0, 0, int(bomb_alpha * 255)), site.c_str());

        CircularProgressBar(20, bb_min + ImVec2(bb_size.x - 50, bb_size.y / 2 - 20), 3, 0.5, bomb_alpha);
        draw_list->AddText(font::general, 15, bb_min + ImVec2(bb_size.x - 27 - ImGui::CalcTextSize(time.c_str()).x / 2, bb_size.y / 2 - ImGui::CalcTextSize(time.c_str()).y / 2), ImColor(255, 255, 255, int(bomb_alpha * 255)), time.c_str());

        draw_list->PopClipRect();
    }
    ImGui::End();
    ImGui::PopStyleVar();
}

void DrawLogs()
{
    if (LoggingSystem.empty())
        return;

    float offsety = 0;
    float max_x = 0;

    using LogData = std::tuple<float, float, float, bool, float>;
    static std::unordered_map<std::string, LogData> LogAnimations;
    std::vector<std::string> logs_to_remove;

    ImDrawList* draw_list = ImGui::GetBackgroundDrawList();

    for (const auto& log : LoggingSystem) {
        float sizesummed = ImGui::CalcTextSize(reinterpret_cast<const char*>(log.fontawesome_icon)).x + 3;
        for (const auto& item : log.items)
            sizesummed += ImGui::CalcTextSize(item.second.c_str()).x;

        if (sizesummed > max_x)
            max_x = sizesummed;

        if (LogAnimations.find(log.unique_id) == LogAnimations.end()) {
            LogAnimations[log.unique_id] = std::make_tuple(-(sizesummed + 10), 0.0f, 0.0f, true, 0.0f);
        }

        auto& [posx, posy, alpha, openlog, elapsed_time] = LogAnimations[log.unique_id];

        posy = ImLerp(posy, offsety, ImGui::GetIO().DeltaTime * 8.f);

        if (alpha < 0.1f && !openlog) {
            logs_to_remove.push_back(log.unique_id);
            continue;
        }

        posx = int(ImLerp(posx, openlog ? 0.f : -(sizesummed + 10), ImGui::GetIO().DeltaTime * 8.f));
        alpha = ImLerp(alpha, openlog ? 1.f : 0.0f, ImGui::GetIO().DeltaTime * 8.f);

        ImColor clearaccent = ImColor(c::accent.x, c::accent.y, c::accent.z, alpha);

        ImGui::PushFont(font::fontawesome);
        draw_list->AddText({ 5 + posx, posy }, clearaccent, reinterpret_cast<const char*>(log.fontawesome_icon));
        float text_offset = ImGui::CalcTextSize(reinterpret_cast<const char*>(log.fontawesome_icon)).x + 3;
        ImGui::PopFont();

        for (const auto& item : log.items) {
            draw_list->AddText({ 5 + text_offset + posx, posy }, item.first ? clearaccent : ImColor(255, 255, 255, int(alpha * 255)), item.second.c_str());
            text_offset += ImGui::CalcTextSize(item.second.c_str()).x;
        }

        elapsed_time += ImGui::GetIO().DeltaTime;

        if (elapsed_time >= 5.0f) {
            openlog = false;
            elapsed_time = 0.0f;
        }

        offsety += ImGui::CalcTextSize(log.items[0].second.c_str()).y;
    }

    for (const auto& log_id : logs_to_remove) {
        auto it = std::find_if(LoggingSystem.begin(), LoggingSystem.end(), [&](const LoggerItem& log) {
            return log.unique_id == log_id;
            });
        if (it != LoggingSystem.end())
            LoggingSystem.erase(it);

        LogAnimations.erase(log_id);
    }

}

void CMenu::DrawWatermark()
{
    static float calculated_width = 10;
    static float offset = 0;
    bool toggled = config.misc.miscellaneous.windows->get(0);
    static float cw = 0;
    static bool draw_watermark = false;

    config.misc.miscellaneous.watermark_selectable->SetVisible(config.misc.miscellaneous.windows->get(0));

    if (cw < 5) draw_watermark = config.misc.miscellaneous.windows->get(0); else draw_watermark = true;
    if (draw_watermark)
    {
        auto now = std::chrono::system_clock::now();
        std::time_t current_time = std::chrono::system_clock::to_time_t(now);
        struct tm local_time;
        localtime_s(&local_time, &current_time);
        std::ostringstream time_stream;
        time_stream << std::put_time(&local_time, "%I:%M %p");
        std::string cur_time = time_stream.str();

        auto fps = 1.f / GlobalVars->absoluteframetime;

        struct element {
            element(std::string a, std::string b, std::string c = "")
                : text(a), icon(b), separator("|"), text_alpha(0.0f), icon_alpha(0.0f), separator_alpha(0.0f), extra(c) {}

            std::string text, icon, separator, extra;
            ImVec2 size, text_size, icon_size, separator_size, extra_size;
            float text_alpha, icon_alpha, separator_alpha, extra_alpha;
        };

        std::vector<element> elements;

        elements.push_back(element(" Memedora", "M"));

        if (config.misc.miscellaneous.watermark_selectable->get(0)) // name
        {
            elements.push_back(element(ctx.username, reinterpret_cast<const char*>(ICON_FA_USER), ctx.version));
        }
        if (config.misc.miscellaneous.watermark_selectable->get(1)) // fps
        {
            elements.push_back(element(std::to_string(int(fps)) + " fps", reinterpret_cast<const char*>(ICON_FA_TACHOMETER)));
        }
        if (config.misc.miscellaneous.watermark_selectable->get(2)) // ping //labubu
        {
            if (Cheat.InGame)
                elements.push_back(element(std::to_string(int(EngineClient->GetNetChannelInfo()->GetAvgLatency(FLOW_OUTGOING) * 1000.0f)) + " ping", reinterpret_cast<const char*>(ICON_FA_WIFI)));
        }
        if (config.misc.miscellaneous.watermark_selectable->get(3)) // server ip
        {
            if (Cheat.InGame)
                elements.push_back(element(EngineClient->GetNetChannelInfo()->GetAddress(), reinterpret_cast<const char*>(ICON_FA_SERVER)));
        }
        if (config.misc.miscellaneous.watermark_selectable->get(4)) // time
        {
            elements.push_back(element(cur_time, reinterpret_cast<const char*>(ICON_FA_CLOCK)));
        }

        ImVec2 bb_min, bb_max, displaySize;
        displaySize = ImGui::GetIO().DisplaySize;

        calculated_width = 10;

        for (size_t i = 0; i < elements.size(); ++i) {
            element& elem = elements[i];

            ImGui::PushFont(font::general);
            ImGui::PushFont(font::fontawesome);
            elem.icon_size = ImGui::CalcTextSize(elem.icon.c_str());
            elem.text_size = ImGui::CalcTextSize(elem.text.c_str());
            elem.separator_size = ImGui::CalcTextSize(elem.separator.c_str());
            elem.extra_size = ImGui::CalcTextSize(elem.extra.c_str());
            ImGui::PopFont();
            ImGui::PopFont();

            elem.size = elem.icon_size + elem.text_size + elem.separator_size + elem.extra_size + ImVec2(8, 0);

            calculated_width += elem.size.x;
        }

        cw = ImLerp(cw, toggled ? calculated_width : 0.f, ImGui::GetIO().DeltaTime * 6.f);

        bb_min = { displaySize.x - cw, 7 };
        bb_max = { displaySize.x - 20, bb_min.y + 21 };

        ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
        draw_list->PushClipRect(bb_min - ImVec2(11, 3), bb_max + ImVec2(11, 3), true);

        draw_blur(draw_list);

        draw_list->AddRectFilled(bb_min - ImVec2(10, 2), bb_max + ImVec2(10, 2), ImColor(35, 35, 35, 175), 5);
        draw_list->AddRect(bb_min - ImVec2(10, 2), bb_max + ImVec2(10, 2), ImColor(c::accent.x, c::accent.y, c::accent.z, 0.50f), 5, 0, 2);

        ImGui::PushFont(font::general);
        ImGui::PushFont(font::fontawesome);
        offset = 0;

        for (size_t i = 0; i < elements.size(); ++i) {
            element& elem = elements[i];

            if (i == 0) {
                draw_list->AddImage(pic::logo.texture, { bb_min.x - 2, bb_min.y + 3 }, { bb_min.x + 16, bb_max.y - 2 }, { 0, 0 }, { 1, 1 });
            }
            else {
                draw_list->AddText(font::fontawesome, 12, { bb_min.x + offset, 3 + ((bb_max.y / 2) - elem.icon_size.y / 2 + 2) }, ImColor(c::accent.x, c::accent.y, c::accent.z, 1.f), elem.icon.c_str());
            }

            // text
            draw_list->AddText({ bb_min.x + offset + elem.icon_size.x + 3, 3 + ((bb_max.y / 2) - elem.text_size.y / 2) }, ImColor(255, 255, 255), elem.text.c_str());

            // extra text
            if (elem.extra.length() > 0) {
                draw_list->AddText(font::general, 15, { bb_min.x + offset + elem.icon_size.x + elem.text_size.x + 3, 3 + ((bb_max.y / 2) - elem.text_size.y / 2) }, ImColor(125, 125, 125), elem.extra.c_str());
            }

            // line separator
            if (i != elements.size() - 1) {
                draw_list->AddText(font::general, 15, { bb_min.x + offset + elem.icon_size.x + elem.text_size.x + elem.extra_size.x + 6, 2 + ((bb_max.y / 2) - ImGui::CalcTextSize(elements[i].text.c_str()).y / 2) }, ImColor(125, 125, 125), "|");
            }

            offset += elem.size.x;
        }

        ImGui::PopFont();
        ImGui::PopFont();

        draw_list->PopClipRect();

    }

    calculated_width = 10;
    offset = 0;
}

bool anySelected(std::vector<keybind_element> vec)
{
    for (int i = 0; i < vec.size(); i++)
    {
        if (vec[i].item->get())
            return true;
    }

    return false;
}

void render_indic(std::string icon, std::string text, ImColor col, float dst) {
    auto& io = ImGui::GetIO();
    auto drawList = ImGui::GetBackgroundDrawList();

    const float iconWidth = 20.0f;
    ImVec2 pos = ImFloor({ 35 + iconWidth, io.DisplaySize.y / 2 + io.DisplaySize.y / 6 - dst });

    ImGui::PushFont(font::fontawesomeButBigger);
    drawList->AddText(ImGui::GetFont(), 20.0f, { pos.x - iconWidth + 1, pos.y + 4.f }, IM_COL32(0, 0, 0, 255), icon.c_str(), nullptr, 0.0f, nullptr);
    drawList->AddText(ImGui::GetFont(), 20.0f, { pos.x - iconWidth, pos.y + 3.f }, IM_COL32(255, 255, 255, 255), icon.c_str(), nullptr, 0.0f, nullptr);
    ImGui::PopFont();

    ImGui::PushFont(font::CalibriBold);
    ImVec2 textSize = ImGui::CalcTextSize(text.c_str());

    drawList->AddRectFilledMultiColor({ pos.x - 14.f, pos.y - 5 }, { pos.x + textSize.x / 2 - 7.f, pos.y + textSize.y + 2 },
        IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 30), IM_COL32(0, 0, 0, 30), IM_COL32(0, 0, 0, 0));

    drawList->AddRectFilled({ pos.x + textSize.x / 2 - 7.f, pos.y - 5 }, { pos.x + textSize.x / 2 + 7.f, pos.y + textSize.y + 2 },
        IM_COL32(0, 0, 0, 30));

    drawList->AddRectFilledMultiColor({ pos.x + textSize.x / 2 + 7.f, pos.y - 5 }, { pos.x + textSize.x + 14.f, pos.y + textSize.y + 2 },
        IM_COL32(0, 0, 0, 30), IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 30));

    drawList->AddText({ pos.x + 1, pos.y + 1 }, ImColor(0, 0, 0, 255), text.c_str());
    drawList->AddText({ pos.x, pos.y }, col, text.c_str());

    ImGui::PopFont();
}

#include "../features/RageBot/Exploits.h"
void CMenu::DrawIndicators() {
    if (!Cheat.InGame)
        return;

    float dst = 0.f;
    if (config.misc.miscellaneous.indicators->get()) {
        if (config.ragebot.aimbot.dormant_aim_key->get()) {
            render_indic(reinterpret_cast<const char*>(ICON_FA_BULLSEYE), "DA", ImColor(200, 200, 200, 255), dst);
            dst += 41.f;
        }
        if (config.ragebot.aimbot.doubletap_key->get() && !config.antiaim.misc.fake_duck->get()) {
            ImColor dtColor = (static_cast<float>(ctx.tickbase_shift) / static_cast<float>(Exploits->MaxTickbaseShift()) != 1) ? ImColor(200, 0, 50, 255) : ImColor(200, 200, 200, 255);
            render_indic(reinterpret_cast<const char*>(ICON_FA_CROSSHAIRS), "DT", dtColor, dst);
            dst += 41.f;
        }
        if (config.ragebot.aimbot.hide_shots_key->get()) {
            render_indic(reinterpret_cast<const char*>(ICON_FA_USER_SECRET), "OSAA", ImColor(200, 200, 200, 255), dst);
            dst += 41.f;
        }
        if (config.ragebot.aimbot.peek_assist_keybind->get()) {
            render_indic(reinterpret_cast<const char*>(ICON_FA_EYE), "FS", ImColor(200, 200, 200, 255), dst);
            dst += 41.f;
        }
        if (config.antiaim.misc.fake_duck->get()) {
            render_indic(reinterpret_cast<const char*>(ICON_FA_DUCK), "DUCK", ImColor(200, 200, 200, 255), dst);
            dst += 41.f;
        }
        if (config.ragebot.aimbot.minimum_damage_override_key->get()) {
            render_indic(reinterpret_cast<const char*>(ICON_FA_EXCLAMATION_TRIANGLE), "MD", ImColor(200, 200, 200, 255), dst);
            dst += 41.f;
        }
        if (config.ragebot.aimbot.force_safepoint->get()) {
            render_indic(reinterpret_cast<const char*>(ICON_FA_SHIELD_ALT), "SAFE", ImColor(200, 200, 200, 255), dst);
            dst += 41.f;
        }
        if (config.ragebot.aimbot.force_body_aim->get()) {
            render_indic(reinterpret_cast<const char*>(ICON_FA_BOLT), "BAIM", ImColor(200, 200, 200, 255), dst);
            dst += 41.f;
        }
    }

}

void CMenu::DrawKeybinds()
{
    if (!m_bStartUpAnimationCompleted) // **villager confused noises**
        return;

    keybind_items.clear();

    float max_text_width = 0.0f;
    for (auto& tab : m_Tabs) {
        for (auto& groupbox : tab->groupboxes) {
            for (auto& widget : groupbox->widgets) {
                if (widget->GetType() == WidgetType::KeyBind) // we found keybind we do the funny
                {
                    CKeyBind* keybind = dynamic_cast<CKeyBind*>(widget);

                    if (keybind->get() && keybind->name != "Force thirdperson") // manual check :p
                    {
                        ImGui::PushFont(font::general);
                        float text_size = ImGui::CalcTextSize(keybind->name.c_str()).x * (13.f / 17.f);
                        ImGui::PopFont();
                        if (text_size > max_text_width) max_text_width = text_size;
                        keybind_items.push_back(keybind_element(keybind, keybind->name));
                    }
                }
            }
        }
    }

    m_bKeyBindsToggle = anySelected(keybind_items) && config.misc.miscellaneous.windows->get(1);

    static float keybinds_alpha = 0.f;
    keybinds_alpha = ImLerp(keybinds_alpha, m_bKeyBindsToggle ? 1.0f : (m_bMenuOpened && config.misc.miscellaneous.windows->get(1)) ? 1.0f : 0.0f, ImGui::GetIO().DeltaTime * 12.0f);

    float size = 0.f;
    static float animated_size = 0;
    static float animated_width = 0;
    float item_size = 15;
    for (int i = 0; i < keybind_items.size(); i++)
    {
        size += item_size;
    }

    animated_size = ImLerp(animated_size, m_bKeyBindsToggle ? size : 0.0f, ImGui::GetIO().DeltaTime * 10.f);
    animated_width = ImLerp(animated_width, max_text_width, ImGui::GetIO().DeltaTime * 10.f);
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, keybinds_alpha);

    if (!m_bMenuOpened)
        ImGui::SetNextWindowSize({ animated_width > 1 ? animated_width + 50.f : 150.f,20.f + animated_size });
    else
        ImGui::SetNextWindowSize({ 150.f,25.f + item_size });

    if (keybinds_alpha < 0.1f)
        return;

    ImGui::Begin("Keybinds", 0, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoDecoration);
    {
        ImVec2 bb_min = ImGui::GetWindowPos();
        ImVec2 bb_max = ImGui::GetWindowPos() + ImGui::GetWindowSize();
        ImVec2 bb_size = ImGui::GetWindowSize();

        ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
        draw_list->PushClipRect(bb_min, bb_max + ImVec2(0, 8), true);
        draw_blur(draw_list);
        std::string keybind_txt = "hotkeys";
        const char* keybind_icon = reinterpret_cast<const char*>(ICON_FA_KEYBOARD);

        draw_list->AddRectFilled(bb_min + ImVec2(0, 2), bb_min + ImVec2(bb_size.x, 20.f), ImColor(35, 35, 35, int(keybinds_alpha * 255 / 2)), 5, ImDrawFlags_RoundCornersTop);
        draw_list->AddText(font::general, 14, bb_min + ImVec2(bb_size.x / 2 - ImGui::CalcTextSize(keybind_txt.c_str()).x / 2 + 6 + ImGui::CalcTextSize(keybind_icon).x, 11 - ImGui::CalcTextSize(keybind_txt.c_str()).y / 2), ImColor(255, 255, 255, int(keybinds_alpha * 255)), keybind_txt.c_str());
        ImGui::PushFont(font::fontawesome);
        draw_list->AddText(font::fontawesome, 13, bb_min + ImVec2(bb_size.x / 2 - ImGui::CalcTextSize(keybind_txt.c_str()).x / 2 - ImGui::CalcTextSize(keybind_icon).x / 2, 11 - ImGui::CalcTextSize(keybind_icon).y / 2), ImGui::GetColorU32(c::accent), keybind_icon);
        ImGui::PopFont();

        draw_list->AddRectFilled(bb_min + ImVec2(0, 18), bb_max + ImVec2(0, 7), ImColor(37, 37, 37, int(keybinds_alpha * 255 / 1.1)), 5);

        if (m_bMenuOpened)
        {
            keybind_items.clear();
            keybind_items.push_back(keybind_element(config.customization.test_keybind, "Test Keybind"));
        }

        float offset = 0;
        for (int i = 0; i < keybind_items.size(); i++)
        {
            std::string keybind_type = (keybind_items[i].item->mode == 0 ? "Hold" : keybind_items[i].item->mode == 1 ? "Toggle" : "Always On");
            draw_list->AddText(font::general, 13, bb_min + ImVec2(5, (24 + item_size / 2 + offset) - ImGui::CalcTextSize(keybind_items[i].text.c_str()).y / 2), ImColor(255, 255, 255, int(keybinds_alpha * 255 / 1.05f)), keybind_items[i].text.c_str());

            draw_list->AddText(font::general, 13, bb_min + ImVec2(bb_size.x - 5 - (ImGui::CalcTextSize(keybind_type.c_str()).x * (13.f / 17.f)), (24 + item_size / 2 + offset) - ImGui::CalcTextSize(keybind_type.c_str()).y / 2), ImColor(180, 180, 180, int(keybinds_alpha * 255 / 1.05f)), keybind_type.c_str());

            offset += item_size;
        }

        draw_list->AddRect(bb_min + ImVec2(0, 18), bb_max + ImVec2(0, 7), ImColor(c::accent.x, c::accent.y, c::accent.z, keybinds_alpha / 1.75), 5, 0, 2);
        draw_list->PopClipRect();
    }
    ImGui::End();
    ImGui::PopStyleVar();
}

void CMenu::StartUpAnimation(bool animate)
{
    ImGui::PushFont(font::general);
    static bool start_animation = animate; // set this to true to do the animation
    ImVec2 displaysize = ImGui::GetIO().DisplaySize;
    static ImVec4 background = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
    static ImVec4 image = ImVec4(1.0f, 1.0f, 1.0f, 0.0f);
    static ImVec4 text_color = ImVec4(1.0f, 1.0f, 1.0f, 0.0f); // Start with fully transparent text
    static float elapsed_time = 0.0f;
    static float text_timer = 0.0f;
    static int current_text_index = 0;
    static bool animation_done_set = false; // Tracks whether m_bMenuOpened has been set

    if (start_animation)
        draw_blur(ImGui::GetBackgroundDrawList());

    std::vector<std::string> messages = {
           "i was leading three rounds - drip (endscore 9:6 for Jannes)",
           "bin kein durchzieher wie du im skidden - drip",
           "i pasted random code into the cheat - drip",
           "how lucky can you be bro - drip",
           "dripas smyrda - wooksi & kinija"
    };

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    background = ImLerp(background, start_animation ? ImVec4(ImColor(0, 0, 0, 220)) : ImVec4(ImColor(0, 0, 0, 0)), ImGui::GetIO().DeltaTime * 3.f);
    image = ImLerp(image, start_animation ? ImVec4(ImColor(255, 255, 255, 255)) : ImVec4(ImColor(255, 255, 255, 0)), ImGui::GetIO().DeltaTime * 3.f);

    text_timer += ImGui::GetIO().DeltaTime;
    if (text_timer > 1.5f) {
        text_color = ImLerp(text_color, ImVec4(1.0f, 1.0f, 1.0f, 0.0f), ImGui::GetIO().DeltaTime * 3.f);
        if (text_color.w < 0.1f) {
            current_text_index = std::rand() % messages.size();
            text_timer = 0.0f;
            text_color = ImVec4(1.0f, 1.0f, 1.0f, 0.0f);
        }
    }
    else {
        text_color = ImLerp(text_color, ImVec4(1.0f, 1.0f, 1.0f, 1.0f), ImGui::GetIO().DeltaTime * 3.f);
    }

    ImGui::GetBackgroundDrawList()->AddRectFilled({ 0, 0 }, displaysize, ImGui::GetColorU32(background));
    ImGui::GetBackgroundDrawList()->AddImage(pic::logo.texture, { displaysize.x / 2 - 50, displaysize.y / 2 - 50 }, { displaysize.x / 2 + 50, displaysize.y / 2 + 50 }, { 0, 0 }, { 1, 1 }, ImGui::GetColorU32(image));

    if (ImColor(image).Value.w > 0.9f) {
        elapsed_time += ImGui::GetIO().DeltaTime;
        ImVec2 text_pos = { displaysize.x / 2 - ImGui::CalcTextSize(messages[current_text_index].c_str()).x / 2, displaysize.y / 2 + 60 };
        ImGui::GetBackgroundDrawList()->AddText(text_pos, ImGui::GetColorU32(text_color), messages[current_text_index].c_str());

        if (elapsed_time > 5.0f &&
            background.w <= 1.55f &&    // Ensure background is fully faded out
            image.w <= 1.55f &&         // Ensure image is fully faded out
            text_color.w <= 1.55f)      // Ensure text is fully faded out
        {
            if (!animation_done_set) {
                LoggingSystem.push_back(LoggerItem(LOGGER_IDS++, ICON_FA_INFO, { {false, "Welcome back, "}, {true, ctx.username} }));
                m_bMenuOpened = true;
                m_bStartUpAnimationCompleted = true;
                animation_done_set = true; // Ensure this runs only once
            }
            start_animation = false;
            elapsed_time = 0.0f;
        }
    }
    else {
        elapsed_time = 0.0f;
        animation_done_set = false;
    }
    ImGui::PopFont();
}

void CMenu::SetColors()
{
    auto ConvertToImColor = [](const Color& color) {
        return ImColor(color.r, color.g, color.b, color.a);
        };

    c::accent = ConvertToImColor(config.misc.miscellaneous.Menu_accent->get());
    c::background::bg = ConvertToImColor(config.customization.background->get());

    c::text::text = ConvertToImColor(config.customization.text->get());
    c::text::text_hov = ConvertToImColor(config.customization.text_hover->get());
    c::text::text_active = ConvertToImColor(config.customization.text_active->get());

    c::child::bg = ConvertToImColor(config.customization.child.background->get());
    c::child::border = ConvertToImColor(config.customization.child.border->get());
    c::child::border2 = ConvertToImColor(config.customization.child.border_2->get());
    c::child::border_text = ConvertToImColor(config.customization.child.text->get());

    c::tabs::bg = ConvertToImColor(config.customization.tab.background->get());
    c::tabs::bg_hov = ConvertToImColor(config.customization.tab.background_hover->get());
    c::tabs::bg_active = ConvertToImColor(config.customization.tab.background_active->get());

    c::checkbox::i_bg = ConvertToImColor(config.customization.checkbox.background->get());
    c::checkbox::i_bg_hov = ConvertToImColor(config.customization.checkbox.background_hover->get());
    c::checkbox::i_border = ConvertToImColor(config.customization.checkbox.border->get());

    c::slider::circle = ConvertToImColor(config.customization.slider.circle->get());
    c::slider::circle2 = ConvertToImColor(config.customization.slider.circle_2->get());
    c::slider::i_bg = ConvertToImColor(config.customization.slider.background->get());
    c::slider::i_bg_hov = ConvertToImColor(config.customization.slider.background_hover->get());
    c::slider::i_border = ConvertToImColor(config.customization.slider.border->get());

    c::input_text::i_bg = ConvertToImColor(config.customization.input.background->get());
    c::input_text::i_bg_hov = ConvertToImColor(config.customization.input.background_hover->get());
    c::input_text::i_border = ConvertToImColor(config.customization.input.border->get());

    c::keybind::i_bg = ConvertToImColor(config.customization.keybind.background->get());
    c::keybind::i_bg_hov = ConvertToImColor(config.customization.keybind.background_hover->get());
    c::keybind::i_border = ConvertToImColor(config.customization.keybind.border->get());

    c::combo::i_bg = ConvertToImColor(config.customization.combo.background->get());
    c::combo::i_bg_hov = ConvertToImColor(config.customization.combo.background_hover->get());
    c::combo::i_bg_selected = ConvertToImColor(config.customization.combo.background_active->get());
    c::combo::i_border = ConvertToImColor(config.customization.combo.border->get());

    c::selectable::i_bg = ConvertToImColor(config.customization.selectable.background->get());
    c::selectable::i_bg_hov = ConvertToImColor(config.customization.selectable.background_hover->get());

    c::scroll::i_bg = ConvertToImColor(config.customization.scroll.background->get());
    c::scroll::i_bg_hov = ConvertToImColor(config.customization.scroll.background_hover->get());

    c::picker::i_bg = ConvertToImColor(config.customization.colorpicker.background->get());
    c::picker::i_border = ConvertToImColor(config.customization.colorpicker.border->get());

    c::button::i_bg = ConvertToImColor(config.customization.button.background->get());
    c::button::i_border = ConvertToImColor(config.customization.button.border->get());
}

LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

bool CMenu::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam)) {
        return true;
    }

    ImGuiIO& io = ImGui::GetIO();
    static bool ctrlPressed = false;

    switch (msg)
    {
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
    case WM_MBUTTONUP:
    case WM_MOUSEMOVE:
    case WM_MOUSEWHEEL:
    case WM_MOUSEHWHEEL:
    case WM_LBUTTONDBLCLK:
    case WM_RBUTTONDBLCLK:
    {
        return true;
    }

    case WM_KEYDOWN:
    {
        if (io.WantCaptureKeyboard) {
            if (wParam == VK_BACK) {
                io.AddKeyEvent(ImGuiKey_Backspace, true); // Handle Backspace key
            }
            else if (wParam == VK_CONTROL) {
                if (!ctrlPressed) {
                    io.AddKeyEvent(ImGuiMod_Ctrl, true);
                    ctrlPressed = true;
                }
            }
            else if (wParam == 'C' && ctrlPressed) {
                io.AddKeyEvent(ImGuiKey_C, true); // Handle Ctrl+C
            }
            else if (wParam == 'V' && ctrlPressed) {
                io.AddKeyEvent(ImGuiKey_V, true); // Handle Ctrl+V
            }
            else if (wParam == 'A' && ctrlPressed) {
                io.AddKeyEvent(ImGuiKey_A, true); // Handle Ctrl+A
            }
            return true;
        }
        break;
    }

    case WM_KEYUP:
    {
        if (io.WantCaptureKeyboard) {
            if (wParam == VK_BACK) {
                io.AddKeyEvent(ImGuiKey_Backspace, false); // Release Backspace key
            }
            else if (wParam == VK_CONTROL) {
                io.AddKeyEvent(ImGuiMod_Ctrl, false);
                ctrlPressed = false;
            }
            else if (wParam == 'C') {
                io.AddKeyEvent(ImGuiKey_C, false); // Release C key
            }
            else if (wParam == 'V') {
                io.AddKeyEvent(ImGuiKey_V, false); // Release V key
            }
            else if (wParam == 'A') {
                io.AddKeyEvent(ImGuiKey_A, false); // Release A key
            }
            return true;
        }
        break;
    }

    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP:
    case WM_CHAR:
    {
        // Handle the input and see if ImGui wants it
        ImGuiIO& io = ImGui::GetIO();
        if (io.WantCaptureKeyboard) {
            return true;
        }
        break;
    }

    default:
    {
        break;
    }
    }

    return false; // Allow other parts of your application to process these messages.
}

void CMenu::RecalculateGroupboxes() {
    const float groupbox_width = m_WindowSize.x / 2 - 220 / 2 + 67.5;
    const ImVec2 base_position(65, 20);
    const ImVec2 container_size(groupbox_width * 2, m_WindowSize.y - base_position.y - 10);

    // size.x - (181 + (spacing.x + 24)))

    ImVec2 savedsp = m_ItemSpacing;

    m_ItemSpacing = { 10,10 };

    for (auto tab : m_Tabs) {
        std::vector<CMenuGroupbox*>& groupboxes = tab->groupboxes;
        const float gb_width = groupboxes.size() > 1 ? groupbox_width : (m_WindowSize.x - 75);

        float total_relative[2] = { 0.f, 0.f };
        int n_groupboxes[2] = { 0, 0 };
        for (auto gb : groupboxes) {
            total_relative[gb->column] += gb->relative_size;
            n_groupboxes[gb->column]++;
        }

        float available_space[2] = { container_size.y - m_ItemSpacing.y * (n_groupboxes[0] - 1), container_size.y - m_ItemSpacing.y * (n_groupboxes[1] - 1) };
        float current_position[2] = { 0.f, 0.f };

        for (auto gb : groupboxes) {
            gb->position.y = base_position.y + current_position[gb->column];
            gb->position.x = base_position.x + (gb_width + m_ItemSpacing.x) * gb->column;
            gb->size.x = gb_width;
            gb->size.y = available_space[gb->column] * (gb->relative_size / total_relative[gb->column]);

            current_position[gb->column] += gb->size.y + m_ItemSpacing.y;
        }
    }

    m_ItemSpacing = savedsp;
}

CMenuTab* CMenu::AddTab(const std::string& tab, DXImage icon) {
    CMenuTab* result = new CMenuTab;

    result->icon = icon.texture;
    result->icon_size = ImVec2(icon.width, icon.height);
    result->name = tab;

    m_Tabs.push_back(result);

    return result;
}

CMenuGroupbox* CMenu::AddGroupBox(const std::string& tab, const std::string& groupbox, float realtive_size, int column) {
    CMenuTab* _tab = Menu->FindTab(tab);

    if (!_tab)
        return nullptr;

    CMenuGroupbox* gb = new CMenuGroupbox;

    if (column == -1) {
        int n_columns[2]{ 0, 0 };

        for (auto gb : _tab->groupboxes) {
            n_columns[gb->column]++;
        }

        gb->column = (n_columns[0] <= n_columns[1]) ? 0 : 1;
    }
    else {
        gb->column = column;
    }

    gb->name = groupbox;
    gb->parent = _tab;

    _tab->groupboxes.push_back(gb);

    RecalculateGroupboxes();

    return gb;
}

void CMenuGroupbox::Render() {
    ImGui::SetCursorPos(position);

    ImGui::BeginGroup();
    ImGui::BeginChild(name.c_str(), size);

    // fixed spacing
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() - 20);


    for (int i = 0; i < widgets.size(); i++) {
        auto el = widgets[i];
        if (!el || !el->visible || el->GetType() == WidgetType::ColorPicker || el->GetType() == WidgetType::KeyBind)
            continue;

        el->Render();
    }

    ImGui::EndChild();
    ImGui::EndGroup();
}

bool CKeyBind::get() {
    if (key == 0)
        return false;

    if (mode == 2)
        return true;

    if (!ctx.console_visible && ctx.active_app && GetAsyncKeyState(key) & 0x8000) {
        if (!pressed_once) {
            pressed_once = true;
            toggled = !toggled;
        }
    }
    else {
        pressed_once = false;
    }

    if (mode == 1) {
        return toggled;
    }
    else {
        return ctx.active_app && !ctx.console_visible && (GetAsyncKeyState(key) & 0x8000);
    }
};

void CCheckBox::Render() {
    if (ImGui::Checkbox(name.c_str(), &value)) {
        for (auto& cb : callbacks)
            cb();
        for (auto lcb : lua_callbacks) {
            auto res = lcb.func();
            if (!res.valid()) {
                sol::error er = res;
                Console->Error(er.what());
            }
        }
    }

    if (additional) {
        ImGui::SetCursorPos(ImGui::GetCursorPos() - ImVec2(0, (ImGui::GetStyle().ItemSpacing.y * 2) + 4));
        additional->Render();
    }
}

void CSliderInt::Render() {
    if (ImGui::SliderInt(name.c_str(), &value, min, max, format.c_str(), flags)) {
        for (auto& cb : callbacks)
            cb();
        for (auto lcb : lua_callbacks) {
            auto res = lcb.func();
            if (!res.valid()) {
                sol::error er = res;
                Console->Error(er.what());
            }
        }
    }
}

void CSliderFloat::Render() {
    if (ImGui::SliderFloat(name.c_str(), &value, min, max, format.c_str(), flags)) {
        for (auto& cb : callbacks)
            cb();
        for (auto lcb : lua_callbacks) {
            auto res = lcb.func();
            if (!res.valid()) {
                sol::error er = res;
                Console->Error(er.what());
            }
        }
    }
}

void CKeyBind::Render() {
    if (ImGui::Keybind(name.c_str(), &key, &mode, false)) {
        if (key == VK_ESCAPE)
            key = 0;

        for (auto& cb : callbacks)
            cb();
        for (auto lcb : lua_callbacks) {
            auto res = lcb.func();
            if (!res.valid()) {
                sol::error er = res;
                Console->Error(er.what());
            }
        }
    }
}

void CLabel::Render() {
    ImGui::Text(name.c_str());

    if (additional) {
        ImGui::SetCursorPos(ImGui::GetCursorPos() - ImVec2(0, (ImGui::GetStyle().ItemSpacing.y * 2) + 4));
        additional->Render();
    }
}

void CColorPicker::Render() {
    if (ImGui::ColorEdit4(name.c_str(), value, ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar | (has_alpha ? 0 : ImGuiColorEditFlags_NoAlpha))) {
        for (auto& cb : callbacks)
            cb();
        for (auto lcb : lua_callbacks) {
            auto res = lcb.func();
            if (!res.valid()) {
                sol::error er = res;
                Console->Error(er.what());
            }
        }
    }
}

void CComboBox::Render() {
    if (ImGui::Combo(name.c_str(), &value, elements.data(), static_cast<int>(elements.size()), 5, ImGui::GetContentRegionMax().x - ImGui::GetStyle().WindowPadding.x)) {
        for (auto& cb : callbacks)
            cb();
        for (auto lcb : lua_callbacks) {
            auto res = lcb.func();
            if (!res.valid()) {
                sol::error er = res;
                Console->Error(er.what());
            }
        }
    }
}

void CListBox::Render() { // For some magic reason the listbox in imgui has been violated by some gay monkey and its broken -Mk
    int listbox_height = 10;
    if (ImGui::ListBox(name.c_str(), &value, elements.data(), static_cast<int>(elements.size()), listbox_height)) {
        for (auto& cb : callbacks) {
            cb();
        }
        for (auto lcb : lua_callbacks) {
            auto res = lcb.func();
            if (!res.valid()) {
                sol::error er = res;
                Console->Error(er.what());
            }
        }
    }
}

void CMultiCombo::Render() {
    if (ImGui::MultiCombo(name.c_str(), value, elements.data(), elements.size(), ImGui::GetContentRegionMax().x - ImGui::GetStyle().WindowPadding.x)) {
        for (auto& cb : callbacks)
            cb();
        for (auto lcb : lua_callbacks) {
            auto res = lcb.func();
            if (!res.valid()) {
                sol::error er = res;
                Console->Error(er.what());
            }
        }
    }
}

void CButton::Render() {
    if (ImGui::Button(name.c_str(), { ImGui::CalcTextSize(name.c_str()).x + 25,27 })) {
        for (auto& cb : callbacks)
            cb();
        for (auto lcb : lua_callbacks) {
            auto res = lcb.func();
            if (!res.valid()) {
                sol::error er = res;
                Console->Error(er.what());
            }
        }
    }
}

void CInputBox::Render() {
    if (ImGui::TextField(name.c_str(), nullptr, buf, 128, flags)) {
        for (auto& cb : callbacks)
            cb();
        for (auto lcb : lua_callbacks) {
            auto res = lcb.func();
            if (!res.valid()) {
                sol::error er = res;
                Console->Error(er.what());
            }
        }
    }
}

CMenuTab* CMenu::FindTab(const std::string& name) {
    for (auto tab : m_Tabs)
        if (tab->name == name)
            return tab;

    return nullptr;
}

CMenuGroupbox* CMenu::FindGroupbox(const std::string& tab, const std::string& groupbox) {
    CMenuTab* _tab = FindTab(tab);

    if (!_tab)
        return nullptr;

    for (auto gb : _tab->groupboxes) {
        if (gb->name == groupbox)
            return gb;
    }

    return nullptr;
}

IBaseWidget* CMenu::FindItem(const std::string& tab, const std::string& groupbox, const std::string& name, WidgetType type) {
    CMenuGroupbox* gb = FindGroupbox(tab, groupbox);

    if (!gb)
        return nullptr;

    for (auto item : gb->widgets)
        if (item->name == name && ((type == WidgetType::Any && item->GetType() != WidgetType::Label) || type == item->GetType()))
            return item;

    return nullptr;
}

std::vector<IBaseWidget*> CMenu::GetKeyBinds() {
    return m_KeyBinds;
}

void CMenu::RemoveItem(IBaseWidget* widget) {
    CMenuGroupbox* gb = widget->parent;

    if (widget->GetType() == WidgetType::KeyBind) {
        for (auto it = m_KeyBinds.begin(); it != m_KeyBinds.end();) {
            if (*it == widget) {
                it = m_KeyBinds.erase(it);
                continue;
            }

            it++;
        }
    }

    for (auto it = gb->widgets.begin(); it != gb->widgets.end(); it++) {
        if (*it == widget) {
            if (widget->GetType() == WidgetType::MultiCombo || widget->GetType() == WidgetType::Combo) {
                CComboBox* box = reinterpret_cast<CComboBox*>(widget);

                for (auto st : box->elements)
                    delete[] st;
            }

            gb->widgets.erase(it);

            delete widget;
            return;
        }
    }
}

void CMenu::RemoveGroupBox(CMenuGroupbox* gb) {
    for (auto it = gb->parent->groupboxes.begin(); it != gb->parent->groupboxes.end(); it++) {
        if (*it == gb) {
            gb->parent->groupboxes.erase(it);

            delete gb;
            return;
        }
    }
}

void CMenu::RemoveTab(CMenuTab* tab) {
    for (auto it = m_Tabs.begin(); it != m_Tabs.end(); it++) {
        if (*it == tab) {
            m_Tabs.erase(it);

            delete tab;
            return;
        }
    }
}

CCheckBox* CMenuGroupbox::AddCheckBox(const std::string& name, bool init) {
    CCheckBox* item = new CCheckBox;

    item->name = name;
    item->parent = this;
    item->value = init;

    widgets.push_back(item);

    return item;
}

CSliderInt* CMenuGroupbox::AddSliderInt(const std::string& name, int min, int max, int init, const std::string& format, ImGuiSliderFlags flags) {
    CSliderInt* item = new CSliderInt;

    item->name = name;
    item->parent = this;
    item->min = min;
    item->max = max;
    item->value = init;
    item->format = format;
    item->flags = flags;

    widgets.push_back(item);

    return item;
}

CSliderFloat* CMenuGroupbox::AddSliderFloat(const std::string& name, float min, float max, float init, const std::string& format, ImGuiSliderFlags flags) {
    CSliderFloat* item = new CSliderFloat;

    item->name = name;
    item->parent = this;
    item->min = min;
    item->max = max;
    item->value = init;
    item->format = format;
    item->flags = flags;

    widgets.push_back(item);

    return item;
}

CKeyBind* CMenuGroupbox::AddKeyBind(const std::string& name) {
    IBaseWidget* parent_item = Menu->FindItem(parent->name, this->name, name);

    if (!parent_item)
        parent_item = AddLabel(name);

    CKeyBind* item = new CKeyBind;

    item->name = name;
    item->parent = this;
    item->parent_item = parent_item;
    parent_item->additional = item;

    widgets.push_back(item);
    Menu->m_KeyBinds.push_back(item);

    return item;
}

CLabel* CMenuGroupbox::AddLabel(const std::string& name) {
    CLabel* item = new CLabel;

    item->name = name;
    item->parent = this;

    widgets.push_back(item);

    return item;
}

CColorPicker* CMenuGroupbox::AddColorPicker(const std::string& name, Color init, bool has_alpha) {
    IBaseWidget* parent_item = Menu->FindItem(parent->name, this->name, name);

    if (!parent_item)
        parent_item = AddLabel(name);

    CColorPicker* item = new CColorPicker;

    item->name = name;
    item->parent = this;
    item->parent_item = parent_item;
    parent_item->additional = item;
    item->value[0] = init.r / 255.f;
    item->value[1] = init.g / 255.f;
    item->value[2] = init.b / 255.f;
    item->value[3] = init.a / 255.f;
    item->has_alpha = has_alpha;

    widgets.push_back(item);

    return item;
}

CComboBox* CMenuGroupbox::AddComboBox(const std::string& name, std::vector<std::string> items) {
    CComboBox* item = new CComboBox;

    item->name = name;
    item->parent = this;

    std::vector<const char*> elems;
    for (auto st : items) {
        char* buf = new char[st.size() + 1];
        memcpy(buf, st.c_str(), st.size());
        buf[st.size()] = 0;
        elems.push_back(buf);
    }
    item->elements = elems;

    widgets.push_back(item);

    return item;
}

CListBox* CMenuGroupbox::AddListBox(const std::string& name, std::vector<std::string> items) {
    CListBox* item = new CListBox;

    item->name = name;
    item->parent = this;

    std::vector<const char*> elems;
    for (auto st : items) {
        char* buf = new char[st.size() + 1];
        memcpy(buf, st.c_str(), st.size());
        buf[st.size()] = 0;
        elems.push_back(buf);
    }
    item->elements = elems;

    widgets.push_back(item);

    return item;
}

CMultiCombo* CMenuGroupbox::AddMultiCombo(const std::string& name, std::vector<std::string> items) {
    CMultiCombo* item = new CMultiCombo;

    item->name = name;
    item->parent = this;

    std::vector<const char*> elems;
    for (auto st : items) {
        char* buf = new char[st.size() + 1];
        memcpy(buf, st.c_str(), st.size());
        buf[st.size()] = 0;
        elems.push_back(buf);
    }
    item->elements = elems;

    widgets.push_back(item);

    return item;
}

CButton* CMenuGroupbox::AddButton(const std::string& name) {
    CButton* item = new CButton;

    item->name = name;
    item->parent = this;

    widgets.push_back(item);

    return item;
}

CInputBox* CMenuGroupbox::AddInput(const std::string& name, const std::string& init, ImGuiInputTextFlags flags) {
    CInputBox* item = new CInputBox;

    item->name = name;
    item->parent = this;
    item->flags = flags;

    memset(item->buf, 0, 64);
    std::memcpy(item->buf, init.c_str(), min(init.size(), 64));

    widgets.push_back(item);

    return item;
}