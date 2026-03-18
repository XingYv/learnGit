#pragma once
#include <UnigineNode.h>
#include <UnigineEditor.h>
#include <UnigineGame.h>
#include <UnigineRender.h>
#include <UnigineFileSystem.h>
#include <UnigineMaterials.h>
#include <UnigineInput.h>

#include "Utils.h"

#include "tank.h"
#include "data.h"
using namespace Unigine;
using namespace Math;



class Gui_setting
{
public:
	Gui_setting();
	~Gui_setting();

	Editor* editor;
	Game* game;
	Render* render;
	NodePtr  weather_node, sun_moon,moon_ice,moon_plan_moution,moon_Desert,sunny_node,night_ice_des_cluod,night_plan_mountion_cloud, rain, snow,rain_particle,rain_decal,rain_decal_Global1, rain_decal_Global,snow_particle,tankelizi1, tankelizi2, tankelizi3;
	ObjectParticlesPtr particles_rain_system; // 雨滴粒子系统指针
	NodePtr  terrian, Attack_target_node_clone, sun_node, moon_node;
	NodePtr world_fog, world_fog1, world_fog2, world_fog3, world_fog4;
	NodePtr  tank_node, Armored_car, aqtk_node, anbao_node, diaobao_node, Bunker, Build, lanjian07;
	NodePtr Attack_Target_node; //Attack_Target_sign_node;
	NodePtr lanjian07_jingtou_node, lanjian07_jingtou_les_node;
	PlayerDummyPtr lanjian07_jingtou_les;
	NodePtr ceshidian1, ceshidian2, ceshidian2_1, ceshidian2_2, mass_fog_node;
	double path_length;

	//������					9-6			���������˶�
	Vec3 up = { 0.0f, 0.0f, 1.0f };
	Vec3 pos_target;
	Vec3 pos_target_right;
	Vec3 pos_target_left;

	MaterialPtr mass_fog_mat;

	RenderEnvironmentPresetPtr fog;
	void Gui_set_init(int terrian_flag, int weather_no, int target_type, int Wu, int firing_mode, int Wendu, int target_Battlefield, float speed);
	void weather_init(int weather, int target_type, int Wu);
	void terrian_init(int terrian_flag);
	void time_init(int firing_mode, int Wendu);
	void Target_type_init(int target_type, int target_distance, float speed);
	void firing_position(int terrian_flag,int Battlefield_number, int target_type,float speed);
	void target_updata(float speed, float ifps);
	void jingdian_updata(float ifps);
	void Classic_subjects();

	Vec3 path_dir;
	Vec3 path_init_dir;
	ObjectTerrainGlobalPtr terrain_data;
	float speed_ratio = 1.0;
	double getTerrainHeightAt(ObjectTerrainGlobalPtr terrainPtr, Vec3 player_position);

	tank track_vehicle_instance;
	

	void update(float ifps,float move, int target_type, float speed, float wu_para1, float wu_para2);
	void WingManMove();
	void flush(int target_type);
	void shutdown();
	void Loadtarget();
	void RestoreTargetName();
	void stopWeatherSounds();  // 停止天气音效(雨、雪等)
	bool bLoadTank = false;
	bool bLoadArmedCar = false;
	bool bLoadAqtk = false;
	float wu_para1_new = 0.0, wu_para1_old = 0.0, wu_para2_new = 0.0, wu_para2_old = 0.0;
	int new_train_time, old_train_time;

	Vector<NodePtr>target_nodes_vector;//�Ż�
};

