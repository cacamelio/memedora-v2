#include "UI.h"
#include "../SDK/Config.h"

#include "../Features/Visuals/SkinChanger.h"
#include "../Features/Visuals/World.h"

#include "../securitysolutions/xor.hpp"


void CMenu::SetupUI() {
	AddTab(xo("Aimbot"), pic::tab::aimbot);
	AddTab(xo("Anti aim"), pic::tab::antiaim);
	AddTab(xo("Player"), pic::tab::players);
	AddTab(xo("Visuals"), pic::tab::visuals);
	AddTab(xo("Misc"), pic::tab::misc);
	AddTab(xo("Skins"), pic::tab::skins);
	AddTab(xo("Logo"), pic::logo);
	AddTab(xo("UserPicture"), pic::logo);

	auto credits = AddGroupBox(xo("Logo"), xo("Credits"));
	auto customization = AddGroupBox(xo("Logo"), xo("Customize"));

	//auto userpicture = AddGroupBox(xo("UserPicture"), xo("Config"));
	//auto lua = AddGroupBox(xo("UserPicture"), xo("Lua"));


	auto aimbot = AddGroupBox(xo("Aimbot"), xo("Aimbot"));
	auto aim_settings = AddGroupBox(xo("Aimbot"), xo("Settings"));
	
	auto aa_angles = AddGroupBox(xo("Anti aim"), xo("Angles"));
	auto fake_lag = AddGroupBox(xo("Anti aim"), xo("Fake lag"), 0.8f, 1);
	auto aa_other = AddGroupBox(xo("Anti aim"), xo("Other"), 1.f, 1);

	auto player_esp = AddGroupBox(xo("Player"), xo("ESP"));
	auto chams = AddGroupBox(xo("Player"), xo("Chams"));

	auto other_esp = AddGroupBox(xo("Visuals"), xo("Other ESP"));
	auto effects = AddGroupBox(xo("Visuals"), xo("Effects"));

	auto misc = AddGroupBox(xo("Misc"), xo("Miscellaneous"));
	auto movement = AddGroupBox("Misc", "Movement");

	auto skins = AddGroupBox(xo("Skins"), xo("Skins"));
	auto models = AddGroupBox(xo("Skins"), xo("Models"));

	auto configs = AddGroupBox(xo("UserPicture"), xo("Config"));
	auto scripts = AddGroupBox(xo("UserPicture"), xo("Scripts"));

	CLabel* Wooksi = credits->AddLabel("Wooksi 'owner/dev/lead dev' ");
	CLabel* Scout = credits->AddLabel("Scout 'dev/lead dev' ");
	CLabel* Mk = credits->AddLabel("Masterking 'ui/imgui' ");
	CLabel* Kxrol1s = credits->AddLabel("Kxrol1s 'ui/ui.x' ");
	CLabel* cacamelio = credits->AddLabel(" cacamelio - simply best ");
	CLabel* cacamelio_link = credits->AddLabel(" t.me/meliohub ");

	customization->AddCheckBox("Test Checkbox");
	customization->AddSliderInt("Test Slider", 0, 10, 5);
	customization->AddInput("Test TextBox", "Test Text");
	customization->AddKeyBind("Test Keybind");
	customization->AddComboBox("Test ComboBox", { "First","Second","Third","Fourth" });
	customization->AddButton("Test Button");

	config.misc.miscellaneous.Menu_accent = customization->AddColorPicker("Accent", Color(193, 154, 164), false);
	config.customization.background = customization->AddColorPicker("Background", Color(21, 21, 21, 255), false);
	config.customization.text = customization->AddColorPicker("Text", Color(255, 255, 255, 100), false);
	config.customization.text_hover = customization->AddColorPicker("Text Hover", Color(255, 255, 255, 150), false);
	config.customization.text_active = customization->AddColorPicker("Text Active", Color(255, 255, 255, 255), false);

	config.customization.child.background = customization->AddColorPicker("Child Background", Color(27, 27, 27, 255), false);
	config.customization.child.border = customization->AddColorPicker("Child Border", Color(37, 37, 37, 255), false);
	config.customization.child.border_2 = customization->AddColorPicker("Child Border 2", Color(45, 45, 45, 255), false);
	config.customization.child.text = customization->AddColorPicker("Child Text", Color(113, 113, 113, 255), false);

	config.customization.tab.background = customization->AddColorPicker("Tab Background", Color(34, 34, 34, 255), false);
	config.customization.tab.background_hover = customization->AddColorPicker("Tab Bg Hover", Color(40, 40, 40, 255), false);
	config.customization.tab.background_active = customization->AddColorPicker("Tab Bg Active", Color(45, 45, 45, 255), false);

	config.customization.checkbox.background = customization->AddColorPicker("Checkbox Bg", Color(23, 23, 23, 255), false);
	config.customization.checkbox.background_hover = customization->AddColorPicker("Checkbox Bg Hover", Color(35, 35, 35, 255), false);
	config.customization.checkbox.border = customization->AddColorPicker("Checkbox Border", Color(45, 45, 45, 255), false);

	config.customization.slider.background = customization->AddColorPicker("Slider Background", Color(23, 23, 23, 255), false);
	config.customization.slider.background_hover = customization->AddColorPicker("Slider Bg Hover", Color(35, 35, 35, 255), false);
	config.customization.slider.border = customization->AddColorPicker("Slider Border", Color(45, 45, 45, 255), false);
	config.customization.slider.circle = customization->AddColorPicker("Slider Circle", Color(220, 220, 220, 255), false);
	config.customization.slider.circle_2 = customization->AddColorPicker("Slider Circle 2", Color(180, 180, 180, 255), false);

	config.customization.input.background = customization->AddColorPicker("TextBox Background", Color(23, 23, 23, 255), false);
	config.customization.input.background_hover = customization->AddColorPicker("TextBox Bg Hover", Color(35, 35, 35, 255), false);
	config.customization.input.background_active = customization->AddColorPicker("TextBox Bg Active", Color(35, 35, 35, 255), false);
	config.customization.input.border = customization->AddColorPicker("TextBox Border", Color(45, 45, 45, 255), false);

	config.customization.keybind.background = customization->AddColorPicker("KeyBind Background", Color(23, 23, 23, 45), false);
	config.customization.keybind.background_hover = customization->AddColorPicker("KeyBind Bg Hover", Color(35, 35, 35, 355), false);
	config.customization.keybind.border = customization->AddColorPicker("KeyBind Border", Color(45, 45, 45, 255), false);

	config.customization.combo.background = customization->AddColorPicker("ComboBox Background", Color(23, 23, 23, 255), false);
	config.customization.combo.background_hover = customization->AddColorPicker("ComboBox Bg Hover", Color(35, 35, 35, 255), false);
	config.customization.combo.background_active = customization->AddColorPicker("ComboBox Bg Active", Color(35, 35, 35, 255), false);
	config.customization.combo.border = customization->AddColorPicker("ComboBox Border", Color(45, 45, 45, 255), false);

	config.customization.selectable.background = customization->AddColorPicker("Selectable Background", Color(55, 55, 55, 255), false);
	config.customization.selectable.background_hover = customization->AddColorPicker("Selectable Bg Hover", Color(75, 75, 75, 255), false);

	config.customization.scroll.background = customization->AddColorPicker("ScrollBar Background", Color(45, 45, 45, 255), false);
	config.customization.scroll.background_hover = customization->AddColorPicker("ScrollBar Bg Hover", Color(65, 65, 65, 255), false);

	config.customization.colorpicker.background = customization->AddColorPicker("ColorPicker Background", Color(35, 35, 35, 255), false);
	config.customization.colorpicker.border = customization->AddColorPicker("ColorPicker Border", Color(45, 45, 45, 255), false);

	config.customization.button.background = customization->AddColorPicker("Button Background", Color(35, 35, 35, 255), false);
	config.customization.button.border = customization->AddColorPicker("Button Border", Color(45, 45, 45, 255), false);

	config.ragebot.aimbot.enabled = aimbot->AddCheckBox(xo("Enabled"));
	config.ragebot.aimbot.extrapolation = aimbot->AddComboBox(xo("Extrapolation"), {xo("Disable"), xo("Enable"), xo("Force")});
	config.ragebot.aimbot.dormant_aim = aimbot->AddCheckBox("Dormant aim");
	config.ragebot.aimbot.dormant_aim_key = aimbot->AddKeyBind("Dormant aim");
	config.ragebot.aimbot.extended_backtrack = aimbot->AddCheckBox("Extended backtrack");
	config.ragebot.aimbot.doubletap = aimbot->AddCheckBox("Double Tap");
	config.ragebot.aimbot.doubletap_key = aimbot->AddKeyBind("Double Tap");
	config.ragebot.aimbot.doubletap_options = aimbot->AddMultiCombo("Double Tap options", { "Break LC", "Lag Peek", "Immediate teleport", "Fast throw", "Recharge on error"});
	config.ragebot.aimbot.hide_shots = aimbot->AddCheckBox("Hide Shots");
	config.ragebot.aimbot.hide_shots_key = aimbot->AddKeyBind("Hide Shots");
	config.ragebot.aimbot.force_teleport = aimbot->AddKeyBind("Force Teleport");
	config.ragebot.aimbot.force_body_aim = aimbot->AddKeyBind("Force Body Aim");
	config.ragebot.aimbot.force_safepoint = aimbot->AddKeyBind("Force safepoint");
	config.ragebot.aimbot.minimum_damage_override_key = aimbot->AddKeyBind("Dmg override");
	config.ragebot.aimbot.peek_assist = aimbot->AddCheckBox("Peek Assist");
	config.ragebot.aimbot.peek_assist_color = aimbot->AddColorPicker("Peek Assist");
	config.ragebot.aimbot.peek_assist_keybind = aimbot->AddKeyBind("Peek Assist key");
	config.ragebot.aimbot.peek_assist_on_release = aimbot->AddCheckBox("Retreat on key release");
	config.ragebot.aimbot.show_aimpoints = aimbot->AddCheckBox("Show aim points");
	config.ragebot.aimbot.roll_resolver = aimbot->AddCheckBox("Roll Resolver");
	config.ragebot.aimbot.roll_resolver_key = aimbot->AddKeyBind("Roll Resolver");
	config.ragebot.aimbot.roll_angle = aimbot->AddSliderInt("Roll Angle", -90, 90, 0);
	config.ragebot.aimbot.shoot_safe_low_hp = aimbot->AddCheckBox("Force SP on Low HP");
	config.ragebot.aimbot.show_safepoints = aimbot->AddCheckBox("Show Safepoints");

	config.ragebot.aimbot.extrapolation->SetVisible(false);
	config.ragebot.aimbot.roll_resolver->SetVisible(false);
	config.ragebot.aimbot.roll_resolver_key->SetVisible(false);
	config.ragebot.aimbot.roll_angle->SetVisible(false);
	config.ragebot.aimbot.show_aimpoints->SetVisible(false);
	config.ragebot.aimbot.show_safepoints->SetVisible(false);
	config.ragebot.aimbot.force_teleport->SetVisible(false);
	//config.ragebot.aimbot.show_aimpoints->SetVisible(false);

	config.ragebot.selected_weapon = aim_settings->AddComboBox("Current Weapon", { "Global", "AWP", "Autosniper", "Scout", "Deagle", "Revolver", "Pistol" });

	auto setup_weapon_config = [this, aim_settings](weapon_settings_t& settings) {
		settings.hitboxes = aim_settings->AddMultiCombo(std::format("[{}] {}", settings.weapon_name, "Hitbox"), { "Head", "Chest", "Stomach", "Arms", "Legs", "Feet" });
		settings.multipoints = aim_settings->AddMultiCombo(std::format("[{}] {}", settings.weapon_name, "Multipoints"), { "Head", "Chest", "Stomach" });
		settings.head_point_scale = aim_settings->AddSliderInt(std::format("[{}] {}", settings.weapon_name, "Head scale"), 0, 100, 50, "%d%%");
		settings.body_point_scale = aim_settings->AddSliderInt(std::format("[{}] {}", settings.weapon_name, "Body scale"), 0, 100, 50, "%d%%");
		settings.hitchance = aim_settings->AddSliderInt(std::format("[{}] {}", settings.weapon_name, "Hitchance"), 0, 100, 50, "%d%%");
		settings.minimum_damage = aim_settings->AddSliderInt(std::format("[{}] {}", settings.weapon_name, "Mininum dmg"), 1, 130, 30);
		settings.minimum_damage_override = aim_settings->AddSliderInt(std::format("[{}] {}", settings.weapon_name, "Dmg override"), 1, 130, 10);
		settings.auto_stop = aim_settings->AddMultiCombo(std::format("[{}] {}", settings.weapon_name, "Auto stop"), { "Early", "Move between shots", "In Air" });
		settings.auto_scope = aim_settings->AddCheckBox(std::format("[{}] {}", settings.weapon_name, "Auto scope"));
		settings.delay_shot = aim_settings->AddSliderInt(std::format("[{}] {}", settings.weapon_name, "Delay shot"), 0, 32, 0);
		settings.strict_hitchance = aim_settings->AddCheckBox(std::format("[{}] {}", settings.weapon_name, "Strict hitchance"));
		settings.aim_head_if_safe = aim_settings->AddCheckBox(std::format("[{}] {}", settings.weapon_name, "Aim head if safe"));
	};

	setup_weapon_config(config.ragebot.weapons.global);
	setup_weapon_config(config.ragebot.weapons.awp);
	setup_weapon_config(config.ragebot.weapons.autosniper);
	setup_weapon_config(config.ragebot.weapons.scout);
	setup_weapon_config(config.ragebot.weapons.deagle);
	setup_weapon_config(config.ragebot.weapons.revolver);
	setup_weapon_config(config.ragebot.weapons.pistol);

	config.antiaim.angles.pitch = aa_angles->AddComboBox("Pitch", { "Disabled", "Down", "Up", "nigga wtf"});
	config.antiaim.angles.yaw = aa_angles->AddComboBox("Yaw", { "Forward", "Backward", "At target" });
	config.antiaim.angles.yaw_jitter = aa_angles->AddCheckBox("Yaw jitter");
	config.antiaim.angles.modifier_value = aa_angles->AddSliderInt("Modifier value", -180, 180, 0);
	config.antiaim.angles.manual_left = aa_angles->AddKeyBind("Manual left");
	config.antiaim.angles.manual_right = aa_angles->AddKeyBind("Manual right");
	config.antiaim.angles.manual_options = aa_angles->AddMultiCombo("Manual options", {"Disable jitters", "Freestand"});
	config.antiaim.angles.body_yaw = aa_angles->AddCheckBox("Body yaw");
	config.antiaim.angles.body_yaw_options = aa_angles->AddMultiCombo("Body yaw options", { "Crazy Tech", "Random jitter", "Extended", "Freestand" });
	config.antiaim.angles.body_yaw_limit = aa_angles->AddSliderInt("Limit", 0, 60, 60);
	config.antiaim.angles.inverter = aa_angles->AddKeyBind("Inverter");
	config.antiaim.angles.legacy_desync = aa_angles->AddCheckBox("Legacy Desync");


	config.antiaim.fakelag.enabled = fake_lag->AddCheckBox("Enabled");
	config.antiaim.fakelag.limit = fake_lag->AddSliderInt("Limit", 1, 15, 13);
	config.antiaim.fakelag.variability = fake_lag->AddSliderInt("Variabaility", 0, 14, 1);
	config.antiaim.fakelag.Type = fake_lag->AddComboBox("Fakelag type", { "Static", "Break LC", "Random" });

	config.antiaim.fakelag.variability->SetVisible(false);

	config.antiaim.misc.freestand = aa_other->AddKeyBind("Freestand");
	config.antiaim.misc.fake_duck = aa_other->AddKeyBind("Fake duck");
	config.antiaim.misc.slow_walk = aa_other->AddKeyBind("Slow walk");
	config.antiaim.misc.leg_movement = aa_other->AddComboBox("Leg movement", { "Default", "Sliding", "Walking" });
	config.antiaim.misc.jitter_move = aa_other->AddCheckBox("Jitter move");

	config.visuals.esp.enable = player_esp->AddCheckBox("Enable");
	config.visuals.esp.dormant = player_esp->AddCheckBox("Dormant");
	config.visuals.esp.dormant_color = player_esp->AddColorPicker("Dormant", Color(255, 255, 255, 200));
	
	config.visuals.esp.options = player_esp->AddMultiCombo("Esp elements", { "Box", "Name", "Health", "Ammo", "Weapon Text", "Weapon Icon", });
	config.visuals.esp.flags = player_esp->AddMultiCombo("Flags", { "Armor", "Zoom", "Fake duck", "Exploit", "Break LC", "Bomb", "Resolver", "Hit", "Onshot" });
	config.visuals.esp.box_color = player_esp->AddColorPicker("Bounding box");
	config.visuals.esp.custom_health = player_esp->AddCheckBox("Custom health");
	config.visuals.esp.custom_health_color = player_esp->AddColorPicker("Custom health");
	config.visuals.esp.ammo_color = player_esp->AddColorPicker("Ammo", Color(80, 140, 200));
	config.visuals.esp.name_color = player_esp->AddColorPicker("Name");
	config.visuals.esp.weapon_text_color = player_esp->AddColorPicker("Weapon text");
	config.visuals.esp.weapon_icon_color = player_esp->AddColorPicker("Weapon icon");
	config.visuals.esp.glow = player_esp->AddCheckBox("Glow");
	config.visuals.esp.glow_color = player_esp->AddColorPicker("Glow", Color(180, 60, 120, 155));
	config.visuals.esp.hitsound = player_esp->AddCheckBox("Hit sound");
	config.visuals.esp.show_server_hitboxes = player_esp->AddCheckBox("Show sever hitboxes");
	config.visuals.esp.shared_esp = player_esp->AddCheckBox("Shared ESP");
	config.visuals.esp.share_with_enemies = player_esp->AddCheckBox("Share with enemies");
	config.visuals.esp.anti_fatality = player_esp->AddCheckBox("Anti fatality");
	config.visuals.esp.hitmarker = player_esp->AddCheckBox("Hitmarker");
	config.visuals.esp.hitmarker_color = player_esp->AddColorPicker("Hitmarker");
	config.visuals.esp.damage_marker = player_esp->AddCheckBox("Damage marker");
	config.visuals.esp.damage_marker_color = player_esp->AddColorPicker("Damage marker");

	config.visuals.esp.anti_fatality->SetVisible(false);
	config.visuals.esp.show_server_hitboxes->SetVisible(false);
	config.visuals.esp.box_color->SetVisible(true);
	config.visuals.esp.ammo_color->SetVisible(true);

	config.visuals.chams.chams_selector = chams->AddComboBox("Class", { "Player", "Shot", "Backtrack", "Local", "Attachments", "Viewmodel" });
	config.visuals.chams.enemy = chams->AddCheckBox("Player");
	config.visuals.chams.enemy_invisible = chams->AddCheckBox("Player behind wall");
	config.visuals.chams.enemy_color = chams->AddColorPicker("Player", Color(150, 190, 70));
	config.visuals.chams.enemy_invisible_color = chams->AddColorPicker("Player behind wall", Color(60, 120, 160));
	config.visuals.chams.enemy_second_color = chams->AddColorPicker("Enemy second color");
	config.visuals.chams.enemy_type = chams->AddComboBox("Enemy type", { "Default", "Solid", "Glow", "Glow outlined", "Glow overlay" });
	config.visuals.chams.enemy_glow_thickness = chams->AddSliderFloat("Enemy glow thickness", 0.1f, 9.f, 1.f, "%.1f");
	config.visuals.chams.shot_chams = chams->AddCheckBox("Shot");
	config.visuals.chams.shot_chams_color = chams->AddColorPicker("Shot", Color(100, 100, 100));
	config.visuals.chams.shot_chams_second_color = chams->AddColorPicker("Shot second color");
	config.visuals.chams.shot_chams_type = chams->AddComboBox("Shot type", { "Default", "Solid", "Glow", "Glow outlined" });
	config.visuals.chams.shot_chams_thickness = chams->AddSliderFloat("Shot glow thickness", 0.1f, 9.f, 1.f, "%.1f");
	config.visuals.chams.shot_chams_duration = chams->AddSliderInt("Shot chams duration", 1, 10, 4, "s");
	config.visuals.chams.shot_chams_options = chams->AddMultiCombo("Shot chams options", { "Behind walls", "Last shot only" });
	config.visuals.chams.backtrack_chams = chams->AddCheckBox("Backtrack");
	config.visuals.chams.backtrack_chams_color = chams->AddColorPicker("Backtrack", Color(100, 100, 100));
	config.visuals.chams.backtrack_chams_second_color = chams->AddColorPicker("Backtrack second color");
	config.visuals.chams.backtrack_chams_type = chams->AddComboBox("Backtrack type", { "Default", "Solid", "Glow", "Glow outlined" });
	config.visuals.chams.backtrack_chams_thickness = chams->AddSliderFloat("Backtrack glow thickness", 0.1f, 9.f, 1.f, "%.1f");
	config.visuals.chams.backtrack_chams_interpolate = chams->AddCheckBox("Interpolate");
	config.visuals.chams.local_player = chams->AddCheckBox("Local player");
	config.visuals.chams.local_player_color = chams->AddColorPicker("Local player", Color(100, 100, 100));
	config.visuals.chams.local_player_second_color = chams->AddColorPicker("Local second color");
	config.visuals.chams.local_player_type = chams->AddComboBox("Local type", { "Default", "Solid", "Glow", "Glow outlined", "Glow overlay" });
	config.visuals.chams.local_glow_thickness = chams->AddSliderFloat("Local glow thickness", 0.1f, 9.f, 1.f, "%.1f");
	config.visuals.chams.attachments = chams->AddCheckBox("Attachments");
	config.visuals.chams.attachments_color = chams->AddColorPicker("Attachments");
	config.visuals.chams.attachments_second_color = chams->AddColorPicker("Attachments second color");
	config.visuals.chams.attachments_type = chams->AddComboBox("Attachments type", { "Default", "Solid", "Glow", "Glow outlined", "Glow overlay" });
	config.visuals.chams.attachments_glow_thickness = chams->AddSliderFloat("Attachments glow thickness", 0.1f, 9.f, 1.f, "%.1f");
	config.visuals.chams.viewmodel = chams->AddCheckBox("Viewmodel");
	config.visuals.chams.viewmodel_color = chams->AddColorPicker("Viewmodel");
	config.visuals.chams.viewmodel_second_color = chams->AddColorPicker("Viewmodel second color");
	config.visuals.chams.viewmodel_type = chams->AddComboBox("Viewmodel type", { "Default", "Solid", "Glow", "Glow outlined", "Glow overlay" });
	config.visuals.chams.viewmodel_glow_thickness = chams->AddSliderFloat("Viewmodel glow thickness", 0.1f, 9.f, 1.f, "%.1f");
	config.visuals.chams.disable_model_occlusion = chams->AddCheckBox("Disable model occlusion");

	config.visuals.other_esp.radar = other_esp->AddCheckBox("Radar");
	config.visuals.other_esp.dropped_weapons = other_esp->AddMultiCombo("Dropped weapons", { "Text", "Icon", "Glow" });
	config.visuals.other_esp.dropped_weapons_color = other_esp->AddColorPicker("Dropped weapons");
	config.visuals.other_esp.sniper_crosshair = other_esp->AddCheckBox("Sniper crosshair");
	config.visuals.other_esp.penetration_crosshair = other_esp->AddCheckBox("Penetration crosshair");
	config.visuals.other_esp.bomb = other_esp->AddCheckBox("Bomb");
	config.visuals.other_esp.bomb_color = other_esp->AddColorPicker("Bomb", Color(150, 200, 60));
	config.visuals.other_esp.grenades = other_esp->AddCheckBox("Grenades");
	config.visuals.other_esp.molotov_radius = other_esp->AddCheckBox("Molotov radius");
	config.visuals.other_esp.molotov_radius_color = other_esp->AddColorPicker("Molotov radius", Color(255, 0, 0));
	config.visuals.other_esp.grenade_trajecotry = other_esp->AddCheckBox("Grenade trajectory");
	config.visuals.other_esp.grenade_trajectory_color = other_esp->AddColorPicker("Grenade trajectory", Color(250, 60, 60));
	config.visuals.other_esp.grenade_trajectory_hit_color = other_esp->AddColorPicker("Grenade trajectory (hit)", Color(150, 200, 60));
	config.visuals.other_esp.grenade_proximity_warning = other_esp->AddCheckBox("Grenade proximity warning");
	config.visuals.other_esp.grenade_predict_color = other_esp->AddColorPicker("Grenade predict color");
	config.visuals.other_esp.particles = other_esp->AddMultiCombo("Particles", { "Molotov" });

	config.visuals.other_esp.molotov_radius->SetVisible(false);
	config.visuals.other_esp.molotov_radius_color->SetVisible(false);
	config.visuals.other_esp.dropped_weapons->SetVisible(false);
	config.visuals.other_esp.dropped_weapons_color->SetVisible(false);

	config.visuals.effects.fov = effects->AddSliderInt("Field of view", 80, 130, 90);
	config.visuals.effects.fov_zoom = effects->AddSliderInt("FOV - Zoom", 0, 100, 10, "%d%%");
	config.visuals.effects.fov_second_zoom = effects->AddSliderInt("FOV - Second zoom", 0, 100, 0, "%d%%");
	config.visuals.effects.removals = effects->AddMultiCombo("Removals", { "Post effects", "Fog", "Shadows", "Smoke", "Flashbang", "Blood", "Sprites", "Recoil" });
	config.visuals.effects.remove_scope = effects->AddComboBox("Remove scope", { "Disabled", "Remove overlay", "Remove all" });
	config.visuals.effects.world_color_enable = effects->AddCheckBox("World color");
	config.visuals.effects.world_color = effects->AddColorPicker("World color");
	config.visuals.effects.props_color_enable = effects->AddCheckBox("Props color");
	config.visuals.effects.props_color = effects->AddColorPicker("Props color");
	config.visuals.effects.thirdperson = effects->AddCheckBox("Force thirdperson");
	config.visuals.effects.thirdperson_dead = effects->AddCheckBox("Thirdperson while dead");
	config.visuals.effects.thirdperson_bind = effects->AddKeyBind("Force thirdperson");
	config.visuals.effects.thirdperson_distance = effects->AddSliderInt("Thirdperson distance", 25, 200, 100);
	config.visuals.effects.aspect_ratio = effects->AddSliderFloat("Aspect ratio", 0, 2, 0, "%.2f");
	config.visuals.effects.client_impacts = effects->AddCheckBox("Client impacts");
	config.visuals.effects.client_impacts_color = effects->AddColorPicker("Client impacts", Color(255, 0, 0, 125));
	config.visuals.effects.server_impacts = effects->AddCheckBox("Server impacts");
	config.visuals.effects.server_impacts_color = effects->AddColorPicker("Server impacts", Color(0, 0, 255, 125));
	config.visuals.effects.impacts_duration = effects->AddSliderInt("Duration", 1, 10, 4, "%ds");
	config.visuals.effects.override_skybox = effects->AddComboBox("Override skybox",
		{
			"Disabled",
			"Baggage",
			"Tibet",
			"Clearsky",
			"Clearsky HDR",
			"Embassy",
			"Italy",
			"Jungle",
			"Nukeblank",
			"Office",
			"Daylight 1 HDR",
			"Daylight 2 HDR",
			"Daylight 3 HDR",
			"Daylight 4 HDR",
			"Cloudy",
			"Night 1",
			"Night 2",
			"Night 3",
			"Day 02 HDR",
			"Day 02",
			"Dust",
			"L4D Rural",
			"Vertigo HDR",
			"Vertigoblue HDR",
			"Vertigo",
			"Vietnam"
		}
	);
	config.visuals.effects.skybox_color_enable = effects->AddCheckBox("Skybox color");
	config.visuals.effects.skybox_color = effects->AddColorPicker("Skybox color");
	config.visuals.effects.override_fog = effects->AddCheckBox("Override fog");
	config.visuals.effects.fog_color = effects->AddColorPicker("Override fog");
	config.visuals.effects.fog_start = effects->AddSliderInt("Fog start", 0, 1000, 200);
	config.visuals.effects.fog_end = effects->AddSliderInt("Fog end", 0, 1000, 500);
	config.visuals.effects.fog_density = effects->AddSliderInt("Fog density", 0, 100, 50);
	config.visuals.effects.preserve_killfeed = effects->AddCheckBox("Preserve killfeed");
	config.visuals.effects.custom_sun_direction = effects->AddCheckBox("Custom sun direction");
	config.visuals.effects.sun_pitch = effects->AddSliderInt("Sun pitch", 0, 90, 0);
	config.visuals.effects.sun_yaw = effects->AddSliderInt("Sun yaw", -180, 180, 0);
	config.visuals.effects.sun_distance = effects->AddSliderInt("Sun distance", 0, 2000, 400);
	config.visuals.effects.scope_blend = effects->AddSliderInt("Scope blend", 0, 100, 30, "%d%%");
	config.visuals.effects.viewmodel_scope_alpha = effects->AddSliderInt("Viewmodel scope alpha", 0, 100, 0, "%d%%");

	config.misc.miscellaneous.anti_untrusted = misc->AddCheckBox("Anti untrusted");
	config.misc.miscellaneous.ping_reducer = misc->AddCheckBox("Ping reducer");
	config.misc.miscellaneous.automatic_grenade_release = misc->AddSliderInt("Automatic grenade release", 0, 60, 0, "%ddmg");
	config.misc.miscellaneous.logs = misc->AddMultiCombo("Logs", { "Damage", "Aimbot", "Purchases" });
	config.misc.miscellaneous.auto_buy = misc->AddMultiCombo("Auto buy", { "AWP", "Scout", "Autosniper", "Deagle / R8", "Five-Seven / Tec-9", "Taser", "Armor", "Smoke", "Molotov", "HeGrenade", "Flashbang", "Defuse kit" });
	config.misc.miscellaneous.filter_console = misc->AddCheckBox("Filter console");
	config.misc.miscellaneous.clantag = misc->AddCheckBox("Clantag");
	config.misc.miscellaneous.ad_block = misc->AddCheckBox("Ad block");
	config.misc.miscellaneous.gamesense_mode = misc->AddCheckBox("Gamesense mode");
	config.misc.miscellaneous.indicators = misc->AddCheckBox("Gamesense Indicators");
	config.misc.miscellaneous.bar = misc->AddCheckBox("Gamesense Bar");
	config.misc.miscellaneous.Accent = misc->AddColorPicker("Gamesense Accent", Color(0, 0, 0));
	
	config.misc.miscellaneous.windows = misc->AddMultiCombo("Windows", { "Watermark", "Hotkeys"});

	config.misc.miscellaneous.watermark_selectable = misc->AddMultiCombo("Watermark Addons", { "Name", "Fps", "Ping", "Server Ip", "Time" });

	config.customization.test_keybind = customization->AddKeyBind("Test Keybind");
	config.customization.test_keybind->SetVisible(false);

	config.misc.miscellaneous.ping_spike = misc->AddKeyBind("Ping spike");
	config.misc.miscellaneous.ping_spike_amount = misc->AddSliderInt("Amount", 0, 200, 200, "%dms");

	config.misc.miscellaneous.ping_reducer->SetVisible(false);
	config.misc.miscellaneous.ping_spike->SetVisible(false);
	config.misc.miscellaneous.ping_spike_amount->SetVisible(false);

	config.misc.movement.auto_jump = movement->AddCheckBox("Auto jump");
	config.misc.movement.auto_strafe = movement->AddCheckBox("Auto strafe");
	config.misc.movement.auto_strafe_smooth = movement->AddSliderInt("Auto strafe smooth", 0, 100, 50, "%d%%");
	config.misc.movement.easy_strafe = movement->AddCheckBox("Easy strafe");
	config.misc.movement.super_toss = movement->AddComboBox("Super toss", {"Disabled", "Semi", "Full"});
	config.misc.movement.edge_jump = movement->AddCheckBox("Edge jump");
	config.misc.movement.edge_jump_key = movement->AddKeyBind("Edge jump");
	config.misc.movement.infinity_duck = movement->AddCheckBox("Infinity duck");
	config.misc.movement.quick_stop = movement->AddCheckBox("Quick stop");

	config.skins.enabled = skins->AddCheckBox("Enabled");
	config.skins.stattrack = skins->AddSliderInt("Stattrack", 0, 69420, 1);
	//skins->AddLabel("Skin ID:");
	config.skins.paint_kits = skins->AddComboBox("Paint kits", SkinChanger->GetUIPaintKits());
	config.skins.skinid = skins->AddInput("Skin Id");
	skins->AddLabel("Skin Name: (todo)");
	config.skins.name = skins->AddInput("Skin Name");
    config.skins.add = skins->AddButton("Add");
	config.skins.skinid->SetVisible(false);
	config.skins.add->SetVisible(false);


	config.skins.override_knife = models->AddCheckBox("Override knife");
	config.skins.knife_model = models->AddComboBox("Knife model", SkinChanger->GetUIKnifeModels());
	config.skins.glove_model = models->AddComboBox("Glove model", { "Default", "Bloodhound", "Sporty", "Slick", "Leather Wrap", "Motorcycle", "Specialist", "Hydra" });
	
	config.skins.paint_kits_glove = skins->AddComboBox("Paint kits Glove", SkinChanger->GetUIPaintKitsGloves());

	config.skins.mask_changer = models->AddCheckBox("Enable mask changer");
	config.skins.mask_changer_models = models->AddComboBox("Mask models", {
		"None",
		"Dallas",
		"Battle Mask",
		"Evil Clown",
		"Anaglyph",
		"Boar",
		"Bunny",
		"Bunny Gold",
		"Chains",
		"Chicken",
		"Devil Plastic",
		"Hoxton",
		"Pumpkin",
		"Samurai",
		"Sheep Bloody",
		"Sheep Gold",
		"Sheep Model",
		"Skull",
		"Template",
		"Wolf",
		"Doll",
	});

	config.skins.override_agent = models->AddCheckBox("Override agent");
	config.skins.agent_model_t = models->AddComboBox("Agent model T Side", {
		"Silent | Sir Bloody Darryl",
		"Vypa Sista of the Revolution | Guerrilla Warfare",
		"Medium Rare' Crasswater | Guerrilla Warfare",
		"Crasswater The Forgotten | Guerrilla Warfare",
		"Skullhead | Sir Bloody Darryl",
		"Chef d'Escadron Rouchard | Gendarmerie Nationale",
		"Cmdr. Frank 'Wet Sox' Baroud | SEAL Frogman",
		"Cmdr. Davida 'Goggles' Fernandez | SEAL Frogman",
		"Royale | Sir Bloody Darryl",
		"Loudmouth | Sir Bloody Darryl",
		"Miami | Sir Bloody Darryl",
		"Getaway Sally | Professional",
		"Elite Trapper Solman | Guerrilla Warfare",
		"Bloody Darryl The Strapped | The Professionals",
		"Chem-Haz Capitaine | Gendarmerie Nationale",
		"Lieutenant Rex Krikey | SEAL Frogman",
		"Arno The Overgrown | Guerrilla Warfare",
		"Col. Mangos Dabisi | Guerrilla Warfare",
		"Officer Jacques Beltram | Gendarmerie Nationale",
		"Trapper | Guerrilla Warfare",
		"Lieutenant 'Tree Hugger' Farlow | SWAT",
		"Sous-Lieutenant Medic | Gendarmerie Nationale",
		"Primeiro Tenente | Brazilian 1st Battalion",
		"D Squadron Officer | NZSAS",
		"Trapper Aggressor | Guerrilla Warfare",
		"Aspirant | Gendarmerie Nationale",
		"AGENT Gandon | Professional",
		"Safecracker Voltzmann | Professional",
		"Little Kev | Professional",
		"Blackwolf | Sabre",
		"Rezan the Redshirt | Sabre",
		"Rezan The Ready | Sabre",
		"Maximus | Sabre",
		"Dragomir | Sabre",
		"Dragomir | Sabre Footsoldier",
		"Lt. Commander Ricksaw | NSWC SEAL",
		"Two Times' McCoy | USAF TACP",
		"Two Times' McCoy | USAF Cavalry",
		"Buckshot | NSWC SEAL",
		"Blueberries Buckshot | NSWC SEAL",
		"Seal Team 6 Soldier | NSWC SEAL",
		"3rd Commando Company | KSK",
		"The Doctor' Romanov | Sabre",
		"Michael Syfers| FBI Sniper",
		"Markus Delrow | FBI HRT",
		"Cmdr. Mae | SWAT",
		"1st Lieutenant Farlow | SWAT",
		"John Van Healen Kask | SWAT",
		"Bio-Haz Specialist | SWAT",
		"Chem-Haz Specialist | SWAT",
		"Sergeant Bombson | SWAT",
		"Operator | FBI SWAT",
		"Street Soldier | Phoenix",
		"Slingshot | Phoenix",
		"Enforcer | Phoenix",
		"Soldier | Phoenix",
		"The Elite Mr. Muhlik | Elite Crew",
		"Prof. Shahmat | Elite Crew",
		"Osiris | Elite Crew",
		"Ground Rebel| Elite Crew",
		"Special Agent Ava | FBI",
		"B Squadron Officer | SAS",
		"Jumpsuit A",
		"Jumpsuit B",
		"Jumpsuit C",
		"Anarchist A",
		"Anarchist B",
		"Anarchist C",
		"Separatist A",
		"Separatist B",
		"Separatist C",
		"Separatist D",
		"CTM. FBI",
		"CTM. FBI A",
		"CTM. FBI B",
		"CTM. FBI C",
		"CTM. FBI E",
		"Gign Model A",
		"Gign Model B",
		"Gign Model C",
		"CTM. ST6",
		"CTM. ST6 A",
		"CTM. ST6 B",
		"CTM. ST6 C",
		"CTM. ST6 D",
		"CTM. IDF B",
		"CTM. IDF C",
		"CTM. IDF D",
		"CTM. IDF E",
		"CTM. IDF F",
		"CTM. Swat",
		"TM. Swat A",
		"CTM. Swat B",
		"CTM. Swat C",
		"CTM. Swat D",
		"CTM. Sas",
		"CTM. Gsg9",
		"CTM. Gsg9 A",
		"CTM. Gsg9 B",
		"CTM. Gsg9 C",
		"CTM. Gsg9 D",
		"Professional A",
		"Professional B",
		"Professional C",
		"Professional D",
		"Leet A",
		"Leet B",
		"Leet C",
		"Leet D",
		"Balkan A",
		"Balkan B",
		"Balkan C",
		"Balkan D",
		"Pirate A",
		"Pirate B",
		"Pirate C",
	});

	config.skins.agent_model_ct = models->AddComboBox(xo("Agent model CT Side"), { // todo visa suda
		xo("Silent | Sir Bloody Darryl"),
		xo("Vypa Sista of the Revolution | Guerrilla Warfare"),
		xo("Medium Rare' Crasswater | Guerrilla Warfare"),
		xo("Crasswater The Forgotten | Guerrilla Warfare"),
		xo("Skullhead | Sir Bloody Darryl"),
		xo("Chef d'Escadron Rouchard | Gendarmerie Nationale"),
		xo("Cmdr. Frank 'Wet Sox' Baroud | SEAL Frogman"),
		xo("Cmdr. Davida 'Goggles' Fernandez | SEAL Frogman"),
		xo("Royale | Sir Bloody Darryl"),
		xo("Loudmouth | Sir Bloody Darryl"),
		xo("Miami | Sir Bloody Darryl"),
		xo("Getaway Sally | Professional"),
		xo("Elite Trapper Solman | Guerrilla Warfare"),
		xo("Bloody Darryl The Strapped | The Professionals"),
		xo("Chem-Haz Capitaine | Gendarmerie Nationale"),
		xo("Lieutenant Rex Krikey | SEAL Frogman"),
		xo("Arno The Overgrown | Guerrilla Warfare"),
		xo("Col. Mangos Dabisi | Guerrilla Warfare"),
		xo("Officer Jacques Beltram | Gendarmerie Nationale"),
		xo("Trapper | Guerrilla Warfare"),
		xo("Lieutenant 'Tree Hugger' Farlow | SWAT"),
		xo("Sous-Lieutenant Medic | Gendarmerie Nationale"),
		xo("Primeiro Tenente | Brazilian 1st Battalion"),
		xo("D Squadron Officer | NZSAS"),
		xo("Trapper Aggressor | Guerrilla Warfare"),
		xo("Aspirant | Gendarmerie Nationale"),
		xo("AGENT Gandon | Professional"),
		xo("Safecracker Voltzmann | Professional"),
		xo("Little Kev | Professional"),
		xo("Blackwolf | Sabre"),
		xo("Rezan the Redshirt | Sabre"),
		xo("Rezan The Ready | Sabre"),
		xo("Maximus | Sabre"),
		xo("Dragomir | Sabre"),
		xo("Dragomir | Sabre Footsoldier"),
		xo("Lt. Commander Ricksaw | NSWC SEAL"),
		xo("Two Times' McCoy | USAF TACP"),
		xo("Two Times' McCoy | USAF Cavalry"),
		"Buckshot | NSWC SEAL",
		"Blueberries Buckshot | NSWC SEAL",
		"Seal Team 6 Soldier | NSWC SEAL",
		"3rd Commando Company | KSK",
		"The Doctor' Romanov | Sabre",
		"Michael Syfers| FBI Sniper",
		xo("Markus Delrow | FBI HRT"),
		"Cmdr. Mae | SWAT",
		"1st Lieutenant Farlow | SWAT",
		"John Van Healen Kask | SWAT",
		"Bio-Haz Specialist | SWAT",
		"Chem-Haz Specialist | SWAT",
		"Sergeant Bombson | SWAT",
		xo("Operator | FBI SWAT"),
		"Street Soldier | Phoenix",
		xo("Slingshot | Phoenix"),
		"Enforcer | Phoenix",
		"Soldier | Phoenix",
		"The Elite Mr. Muhlik | Elite Crew",
		"Prof. Shahmat | Elite Crew",
		"Osiris | Elite Crew",
		"Ground Rebel| Elite Crew",
		"Special Agent Ava | FBI",
		"B Squadron Officer | SAS",
		xo("Jumpsuit A"),
		"Jumpsuit B",
		"Jumpsuit C",
		"Anarchist A",
		xo("Anarchist B"),
		"Anarchist C",
		"Separatist A",
		"Separatist B",
		"Separatist C",
		"Separatist D",
		"CTM. FBI",
		"CTM. FBI A",
		"CTM. FBI B",
		"CTM. FBI C",
		"CTM. FBI E",
		xo("Gign Model A"),
		xo("Gign Model B"),
		"Gign Model C",
		"CTM. ST6",
		"CTM. ST6 A",
		"CTM. ST6 B",
		"CTM. ST6 C",
		xo("CTM. ST6 D"),
		"CTM. IDF B",
		xo("CTM. IDF C"),
		xo("CTM. IDF D"),
		xo("CTM. IDF E"),
		xo("CTM. IDF F"),
		xo("CTM. Swat"),
		xo("TM. Swat A"),
		xo("CTM. Swat B"),
		xo("CTM. Swat C"),
		xo("CTM. Swat D"),
		xo("CTM. Sas"),
		xo("CTM. Gsg9"),
		xo("CTM. Gsg9 A"),
		xo("CTM. Gsg9 B"),
		xo("CTM. Gsg9 C"),
		xo("CTM. Gsg9 D"),
		xo("Professional A"),
		xo("Professional B"),
		xo("Professional C"),
		xo("Professional D"),
		xo("Leet A"),
		xo("Leet B"),
		xo("Leet C"),
		xo("Leet D"),
		xo("Balkan A"),
		xo("Balkan B"),
		xo("Balkan C"),
		xo("Balkan D"),
		xo("Pirate A"),
		xo("Pirate B"),
		xo("Pirate C"),
	});

	config.skins.custom_agents = models->AddCheckBox(xo("Enable Custom Skins"));
	config.skins.agent_name_ct = models->AddInput(xo("Agent name CT Side"));
	config.skins.agent_name_t = models->AddInput(xo("Agent name T Side"));

	Config->config_list = configs->AddComboBox(xo("cfglist"), {});
	Config->config_name = configs->AddInput(xo("Config"));
	Config->load_button = configs->AddButton(xo("Load"));
	Config->save_button = configs->AddButton(xo("Save"));
	Config->refresh_button = configs->AddButton(xo("Refresh"));

	Config->lua_list = scripts->AddComboBox(xo("lualist"), {});
	Config->lua_button = scripts->AddButton(xo("Load"));
	Config->lua_button_unload = scripts->AddButton(xo("Unload"));
	Config->lua_refresh = scripts->AddButton(xo("Refresh"));
	Config->lua_save = scripts->AddButton(xo("Save"));

	Config->Init();
	
	config.ragebot.selected_weapon->SetCallback([]() {
		const int selected_weapon = config.ragebot.selected_weapon->get();
		auto& weapon_configs = config.ragebot.weapons;

		weapon_configs.global.SetVisible(selected_weapon == 0);
		weapon_configs.awp.SetVisible(selected_weapon == 1);
		weapon_configs.autosniper.SetVisible(selected_weapon == 2);
		weapon_configs.scout.SetVisible(selected_weapon == 3);
		weapon_configs.deagle.SetVisible(selected_weapon == 4);
		weapon_configs.revolver.SetVisible(selected_weapon == 5);
		weapon_configs.pistol.SetVisible(selected_weapon == 6);
	});

	auto world_modulation_callback = []() {
		ctx.update_nightmode = true;
	};

	config.visuals.effects.world_color_enable->SetCallback(world_modulation_callback);
	config.visuals.effects.skybox_color_enable->SetCallback(world_modulation_callback);
	config.visuals.effects.world_color->SetCallback(world_modulation_callback);
	config.visuals.effects.skybox_color->SetCallback(world_modulation_callback);
	config.visuals.effects.props_color_enable->SetCallback(world_modulation_callback);
	config.visuals.effects.props_color->SetCallback(world_modulation_callback);

	config.visuals.effects.override_skybox->SetCallback([]() {
		World->SkyBox();
	});

	auto world_fog_callback = []() {
		World->Fog();

		config.visuals.effects.fog_density->SetVisible(config.visuals.effects.override_fog->get());
		config.visuals.effects.fog_start->SetVisible(config.visuals.effects.override_fog->get());
		config.visuals.effects.fog_end->SetVisible(config.visuals.effects.override_fog->get());
	};

	config.visuals.effects.override_fog->SetCallback(world_fog_callback);
	config.visuals.effects.fog_color->SetCallback(world_fog_callback);
	config.visuals.effects.fog_density->SetCallback(world_fog_callback);
	config.visuals.effects.fog_start->SetCallback(world_fog_callback);
	config.visuals.effects.fog_end->SetCallback(world_fog_callback);

	config.visuals.effects.removals->SetCallback([]() {
		World->Smoke();
		ctx.update_remove_blood = true;
	});

	config.visuals.effects.custom_sun_direction->SetCallback([]() {
		config.visuals.effects.sun_pitch->SetVisible(config.visuals.effects.custom_sun_direction->get());
		config.visuals.effects.sun_yaw->SetVisible(config.visuals.effects.custom_sun_direction->get());
		config.visuals.effects.sun_distance->SetVisible(config.visuals.effects.custom_sun_direction->get());
	});

	config.visuals.esp.shared_esp->SetCallback([]() {
		config.visuals.esp.share_with_enemies->SetVisible(config.visuals.esp.shared_esp->get());
	});

	config.visuals.chams.chams_selector->SetCallback([]() {
		config.visuals.chams.enemy->SetVisible(config.visuals.chams.chams_selector->get() == 0);
		config.visuals.chams.enemy_color->SetVisible(config.visuals.chams.chams_selector->get() == 0);
		config.visuals.chams.enemy_glow_thickness->SetVisible(config.visuals.chams.chams_selector->get() == 0);
		config.visuals.chams.enemy_invisible->SetVisible(config.visuals.chams.chams_selector->get() == 0);
		config.visuals.chams.enemy_invisible_color->SetVisible(config.visuals.chams.chams_selector->get() == 0);
		config.visuals.chams.enemy_second_color->SetVisible(config.visuals.chams.chams_selector->get() == 0);
		config.visuals.chams.enemy_type->SetVisible(config.visuals.chams.chams_selector->get() == 0);

		config.visuals.chams.shot_chams->SetVisible(config.visuals.chams.chams_selector->get() == 1);
		config.visuals.chams.shot_chams_color->SetVisible(config.visuals.chams.chams_selector->get() == 1);
		config.visuals.chams.shot_chams_type->SetVisible(config.visuals.chams.chams_selector->get() == 1);
		config.visuals.chams.shot_chams_second_color->SetVisible(config.visuals.chams.chams_selector->get() == 1);
		config.visuals.chams.shot_chams_thickness->SetVisible(config.visuals.chams.chams_selector->get() == 1);
		config.visuals.chams.shot_chams_duration->SetVisible(config.visuals.chams.chams_selector->get() == 1);
		config.visuals.chams.shot_chams_options->SetVisible(config.visuals.chams.chams_selector->get() == 1);

		config.visuals.chams.backtrack_chams->SetVisible(config.visuals.chams.chams_selector->get() == 2);
		config.visuals.chams.backtrack_chams_color->SetVisible(config.visuals.chams.chams_selector->get() == 2);
		config.visuals.chams.backtrack_chams_type->SetVisible(config.visuals.chams.chams_selector->get() == 2);
		config.visuals.chams.backtrack_chams_second_color->SetVisible(config.visuals.chams.chams_selector->get() == 2);
		config.visuals.chams.backtrack_chams_thickness->SetVisible(config.visuals.chams.chams_selector->get() == 2);
		config.visuals.chams.backtrack_chams_interpolate->SetVisible(config.visuals.chams.chams_selector->get() == 2);

		config.visuals.chams.local_player->SetVisible(config.visuals.chams.chams_selector->get() == 3);
		config.visuals.chams.local_player_color->SetVisible(config.visuals.chams.chams_selector->get() == 3);
		config.visuals.chams.local_player_type->SetVisible(config.visuals.chams.chams_selector->get() == 3);
		config.visuals.chams.local_player_second_color->SetVisible(config.visuals.chams.chams_selector->get() == 3);
		config.visuals.chams.local_glow_thickness->SetVisible(config.visuals.chams.chams_selector->get() == 3);

		config.visuals.chams.attachments->SetVisible(config.visuals.chams.chams_selector->get() == 4);
		config.visuals.chams.attachments_color->SetVisible(config.visuals.chams.chams_selector->get() == 4);
		config.visuals.chams.attachments_type->SetVisible(config.visuals.chams.chams_selector->get() == 4);
		config.visuals.chams.attachments_second_color->SetVisible(config.visuals.chams.chams_selector->get() == 4);
		config.visuals.chams.attachments_glow_thickness->SetVisible(config.visuals.chams.chams_selector->get() == 4);

		config.visuals.chams.viewmodel->SetVisible(config.visuals.chams.chams_selector->get() == 5);
		config.visuals.chams.viewmodel_color->SetVisible(config.visuals.chams.chams_selector->get() == 5);
		config.visuals.chams.viewmodel_type->SetVisible(config.visuals.chams.chams_selector->get() == 5);
		config.visuals.chams.viewmodel_second_color->SetVisible(config.visuals.chams.chams_selector->get() == 5);
		config.visuals.chams.viewmodel_glow_thickness->SetVisible(config.visuals.chams.chams_selector->get() == 5);
	});

	config.visuals.effects.fov->SetCallback([]() {
		config.visuals.effects.fov_zoom->SetVisible(config.visuals.effects.fov->get() != 90);
		config.visuals.effects.fov_second_zoom->SetVisible(config.visuals.effects.fov->get() != 90);
	});

	config.skins.custom_agents->SetCallback([]() {
		config.skins.agent_name_ct->SetVisible(config.skins.custom_agents);
		config.skins.agent_name_t->SetVisible(config.skins.custom_agents);
		config.skins.override_agent->value = false;
		});
}