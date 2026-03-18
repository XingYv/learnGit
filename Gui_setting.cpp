/*

??Щ???????????????????????????????????????????Ρ??????????????????????????????????????????
*/
#include "Gui_setting.h"

Gui_setting::Gui_setting()
{
}


Gui_setting::~Gui_setting()
{
}
//???Σ??????????????????????????????????????
void Gui_setting::Gui_set_init(int terrian_flag, int weather_no, int target_type, int Wu, int firing_mode, int Wendu, int target_Battlefield, float speed)
{
	editor = Editor::get();    //场景编辑器的指针
	game = Game::get();  //游戏逻辑系统的指针
	render = Render::get();   //渲染系统的指针
	//????????? ??????? ?????? ???????????
	bLoadTank = false;
	bLoadArmedCar = false;
	bLoadAqtk = false;

	Loadtarget();

	NodePtr basic_sky_node = editor->getNodeByName("basic_sky");
	basic_sky_node->setEnabled(0);

	//????
	lanjian07 = editor->getNodeByName("lanjian07");
	lanjian07_jingtou_node = getChildNodeRecursively(lanjian07, "lanjian07_jingtou");
	lanjian07_jingtou_les_node = getChildNodeRecursively(lanjian07_jingtou_node, "lanjian07cam");
	lanjian07_jingtou_les = PlayerDummy::cast(lanjian07_jingtou_les_node);

	//??????? ??????????
	terrian_init(terrian_flag);

	//????Ч??
	weather_node = editor->getNodeByName("weather_group");
	sun_moon = editor->getNodeByName("sun_moon");//???
	sun_node = editor->getNodeByName("sun");
	moon_node = editor->getNodeByName("moon");

	sun_moon->setEnabled(1);
	if (!sun_node->isEnabled())
		sun_node->setEnabled(1);
	if (!moon_node->isEnabled())
		moon_node->setEnabled(1);

	sun_moon->setWorldRotation(Math::quat(Math::vec3(0.0f, 1.0f, 0.0f), 180 - extern_train_time * 3.6));
	sunny_node = getChildNodeRecursively(weather_node, "sunny_cloud");//????

	mass_fog_node = editor->getNodeByName("massfog");
	mass_fog_mat = Materials::get()->findMaterial("volume_fog_tuanwu");
	mass_fog_node->setEnabled(0);

	moon_plan_moution = editor->getNodeByName("moon_plan_montion");
	night_plan_mountion_cloud = getChildNodeRecursively(weather_node, "night_cloud_plan_mountion");
	moon_ice = editor->getNodeByName("moon_ice");
	night_ice_des_cluod = getChildNodeRecursively(weather_node, "night_ice_desert");
	moon_Desert = editor->getNodeByName("moon_Desert");

	if (terrian_flag == 0 || terrian_flag == 3)
	{
		moon_ice->setEnabled(0);
		moon_Desert->setEnabled(0);
		night_ice_des_cluod->setEnabled(0);
		moon_plan_moution->setEnabled(1);
		night_plan_mountion_cloud->setEnabled(1);
	}
	else if (terrian_flag == 1)
	{
		moon_plan_moution->setEnabled(0);
		night_plan_mountion_cloud->setEnabled(0);
		moon_Desert->setEnabled(0);
		moon_ice->setEnabled(1);
		night_ice_des_cluod->setEnabled(1);
	}
	else if (terrian_flag == 2)
	{
		moon_plan_moution->setEnabled(0);
		night_plan_mountion_cloud->setEnabled(0);
		moon_ice->setEnabled(0);
		moon_Desert->setEnabled(1);
		night_ice_des_cluod->setEnabled(1);
	}

	// ==================== 天气节点初始化 ====================
	// 在switch之前统一初始化所有天气节点
	Log::message("========== 开始初始化天气节点 ==========\n");

	// 初始化雨节点
	rain = getChildNodeRecursively(weather_node, "weather_rain");
	if (rain)
	{
		rain->setEnabled(0);  // 先禁用，避免在错误位置播放
		rain_particle = getChildNodeRecursively(rain, "particles_rain");
		rain_decal = getChildNodeRecursively(rain, "rain_dRain_pit09");
		rain_decal_Global = getChildNodeRecursively(rain, "rain_decal");
		rain_decal_Global1 = getChildNodeRecursively(rain, "rain_Rain_pit");
		Log::message("✅ 雨节点初始化成功: %s（已禁用）\n", rain->getName());
	}
	else
	{
		Log::message("❌ 雨节点未找到\n");
	}

	// 初始化雪节点
	snow = getChildNodeRecursively(weather_node, "weather_snow");
	if (snow)
	{
		snow->setEnabled(0);  // 先禁用，避免在错误位置播放
		snow_particle = getChildNodeRecursively(snow, "snow_flakes");
		Log::message("✅ 雪节点初始化成功: %s（已禁用）\n", snow->getName());
	}
	else
	{
		Log::message("❌ 雪节点未找到\n");
	}

	Log::message("========== 天气节点初始化完成 ==========\n");
	// ==================== 初始化完成 ====================

	switch (weather_no)
	{
	case 0://晴
		if (snow)
		{
			snow->setEnabled(0);
			if (snow_particle)
				snow_particle->setEnabled(0);
		}

		if (rain)
		{
			rain->setEnabled(0);
			if (rain_particle)
				rain_particle->setEnabled(0);
			if (rain_decal)
				rain_decal->setEnabled(0);
			if (rain_decal_Global)
				rain_decal_Global->setEnabled(0);
			if (rain_decal_Global1)
				rain_decal_Global1->setEnabled(0);
		}

		//		sun->setEnabled(0);
		break;
	case 1://雨
		if (snow)
		{
			snow->setEnabled(0);
			if (snow_particle)
				snow_particle->setEnabled(0);
		}

		if (rain)
		{
			rain->setEnabled(0);  // 暂时禁用，等weather_init启用
			if (rain_particle)
				rain_particle->setEnabled(0);
			if (rain_decal)
				rain_decal->setEnabled(0);
			if (rain_decal_Global)
				rain_decal_Global->setEnabled(0);
			if (rain_decal_Global1)
				rain_decal_Global1->setEnabled(0);
		}
		break;
	case 2://雪
		if (rain)
		{
			rain->setEnabled(0);
			if (rain_particle)
				rain_particle->setEnabled(0);
			if (rain_decal)
				rain_decal->setEnabled(0);
			if (rain_decal_Global)
				rain_decal_Global->setEnabled(0);
			if (rain_decal_Global1)
				rain_decal_Global1->setEnabled(0);
		}

		if (snow)
		{
			snow->setEnabled(0);  // 暂时禁用，等weather_init启用
			if (snow_particle)
				snow_particle->setEnabled(0);
		}
		break;
	}

	if (Wu > 0)
	{
		fog = Render::get()->getEnvironmentPreset(1);//?????
		world_fog = editor->getNodeByName("world_fog_1");//????? ????????????
		world_fog1 = editor->getNodeByName("world_fog_2");
		world_fog2 = editor->getNodeByName("world_fog_3");
		world_fog3 = editor->getNodeByName("world_fog_4");
		world_fog4 = editor->getNodeByName("world_fog_5");
	}
	else
	{
		if (world_fog)
		{
			world_fog->setEnabled(0);
			world_fog1->setEnabled(0);
			world_fog2->setEnabled(0);
			world_fog3->setEnabled(0);
			world_fog4->setEnabled(0);
		}
	}
	//????????? ?????????? ?????????? ????
	weather_init(weather_no, terrian_flag, Wu);

	if (extern_SetWorldMod == 1)
	{
		//??????????? ??????  ????  ???
		Target_type_init(target_type, target_Battlefield, speed);
		//???????? ?????
		time_init(firing_mode, Wendu);

		//???????
		firing_position(terrian_flag, target_Battlefield, target_type, speed);
		if (extern_Firing_mode == 1)
		{
			lanjian07_jingtou_les->setPostMaterials("post_sensor_white_2");
		}
		else
		{
			lanjian07_jingtou_les->setPostMaterials("");
		}
	}
	if (extern_SetWorldMod == 2)
	{
		Classic_subjects();
		// 包含第二tank.h中有车初始化 已经有目标初始化完毕
	}
	//armored_car = new tank();
	//tankptr.init(tank_node, 12, game->getPlayer());
	//armored_car->init(Armored_car, 12, game->getPlayer());
}

void Gui_setting::weather_init(int weather, int target_type, int Wu)
{
	render = Render::get();
	Log::message("========== weather_init 开始 ==========\n");
	Log::message("天气参数: weather=%d, target_type=%d, Wu=%d\n", weather, target_type, Wu);

	//0晴天 1雨天 2雪天
	//天气组为父节点，雨雪为子节点。
	if (weather == 0)
	{
		sunny_node->setEnabled(1);
		particles_rain_system.clear(); // Clear rain particle system pointer
		Log::message("Sunny mode enabled\n");
		//		render->loadSettings("worldrender/ceshi.render");
	}
	else if (weather == 1)
	{
		Log::message("========== 启用雨天效果 ==========\n");
		render->loadSettings("worldrender/rain_day.render");

		if (rain)
		{
			// 🔧 关键修复：禁用视锥体剔除，确保粒子始终可见
			rain->setEnabled(1);
			Log::message("✅ 雨节点已启用（保持原始位置）\n");

			// 遍历并启用所有子节点
			for (int i = 0; i < rain->getNumChildren(); i++)
			{
				NodePtr child = rain->getChild(i);
				child->setEnabled(1);
				Log::message("  子节点: %s, 启用状态: %d\n", child->getName(), child->isEnabled());

				ObjectParticlesPtr particles = ObjectParticles::cast(child);
				if (particles)
				{
					Log::message("    ✅ 粒子系统启用: %s\n", particles->getName());

					// 🎯 关键修复：禁用视锥体剔除，确保粒子在运行时始终可见
					particles->setCulling(0);
					Log::message("    🔧 已禁用视锥体剔除: %s\n", particles->getName());

					// 确保发射器启用
					particles->setEmitterEnabled(1);
					Log::message("    🔧 发射器已启用: %s\n", particles->getName());

					if (strcmp(particles->getName(), "particles_rain") == 0)
					{
						Log::message("    🎯 particles_rain关键修复：移动到摄像机位置\n");

						// 🔧 关键修复：将粒子系统移动到摄像机附近
						if (lanjian07_jingtou_les)
						{
							Vec3 camera_pos = lanjian07_jingtou_les->getWorldPosition();
							Log::message("    📍 摄像机位置: %.2f, %.2f, %.2f\n", camera_pos.x, camera_pos.y, camera_pos.z);

							// 将粒子系统移动到摄像机上方
							Vec3 particle_pos = Vec3(camera_pos.x, camera_pos.y, camera_pos.z + 50);
							particles->setWorldPosition(particle_pos);
							Log::message("    📍 粒子系统已移动到: %.2f, %.2f, %.2f\n", particle_pos.x, particle_pos.y, particle_pos.z);

							// 保存粒子系统指针，用于update中持续更新位置
							particles_rain_system = particles;
							Log::message("    💾 已保存雨滴粒子系统指针\n");
						}
						else
						{
							Log::message("    ❌ 摄像机未找到，无法移动粒子系统\n");
						}
					}

					// 强制重新启用粒子系统
					particles->setEnabled(1);
					Log::message("    🔧 粒子系统强制启用: %s\n", particles->getName());
				}
			}
		}
		else
		{
			Log::message("❌ 雨节点无效，无法启用雨天效果\n");
		}
		Log::message("========== 雨天效果设置完成 ==========\n");
	}
	else if (weather == 2)
	{
		particles_rain_system.clear(); // Clear rain particle system pointer
		Log::message("========== Enabling Snow Effect ==========\n");
		render->loadSettings("worldrender/rain_day.render");

		if (snow)
		{
			// 先设置位置，再启用（避免在错误位置播放）
			Vec3 camera_pos = lanjian07_jingtou_les->getWorldPosition();
			Vec3 snow_pos = camera_pos + Vec3(0, 0, 10);

			Log::message("相机位置: x=%f y=%f z=%f\n", camera_pos.x, camera_pos.y, camera_pos.z);
			Log::message("设置雪节点位置到: x=%f y=%f z=%f\n", snow_pos.x, snow_pos.y, snow_pos.z);

			snow->setWorldPosition(snow_pos);
			snow->setWorldRotation(Math::quat(0, 0, 0));  // 重置旋转
			snow->setEnabled(1);

			Vec3 actual_snow_pos = snow->getWorldPosition();
			Log::message("✅ 雪节点已启用，实际位置: x=%f y=%f z=%f\n", actual_snow_pos.x, actual_snow_pos.y, actual_snow_pos.z);
			Log::message("雪节点启用状态: %d\n", snow->isEnabled());
			Log::message("雪节点子节点数量: %d\n", snow->getNumChildren());

			// 遍历并强制启用所有子节点
			for (int i = 0; i < snow->getNumChildren(); i++)
			{
				NodePtr child = snow->getChild(i);
				child->setEnabled(1);
				Log::message("  子节点: %s, 启用状态: %d\n", child->getName(), child->isEnabled());

				ObjectParticlesPtr particles = ObjectParticles::cast(child);
				if (particles)
				{
					Log::message("    ✅ 粒子系统启用: %s\n", particles->getName());

					// 🎯 关键修复：禁用视锥体剔除，确保粒子在运行时始终可见
					particles->setCulling(0);
					Log::message("    🔧 已禁用视锥体剔除: %s\n", particles->getName());

					// 确保发射器启用
					particles->setEmitterEnabled(1);
					Log::message("    🔧 发射器已启用: %s\n", particles->getName());

					// 针对snow_flakes进行特殊调试
					if (strcmp(particles->getName(), "snow_flakes") == 0)
					{
						Log::message("    🎯 snow_flakes详细信息:\n");
						Vec3 particle_pos = particles->getWorldPosition();
						Log::message("       原始世界位置: x=%f y=%f z=%f\n", particle_pos.x, particle_pos.y, particle_pos.z);

						// 🔧 直接将粒子放在相机正前方很近的位置
						Vec3 new_particle_pos = camera_pos + Vec3(0, 0, 5);  // 相机正前方5个单位
						particles->setWorldPosition(new_particle_pos);
						particles->setWorldRotation(Math::quat(0, 0, 0));  // 重置旋转

						Log::message("    ✅ snow_flakes位置已调整到相机正前方5单位: x=%f y=%f z=%f\n",
							new_particle_pos.x, new_particle_pos.y, new_particle_pos.z);

						// 保存粒子系统指针，用于update中持续更新位置
						//snow_particle = particles;
						Log::message("    💾 已保存雪粒子系统指针\n");

						// 强制刷新粒子系统
						particles->setEnabled(0);
						particles->setEnabled(1);
						Log::message("    ✅ snow_flakes已刷新\n");
					}
				}
			}

			// 如果没有子节点，直接尝试启用之前找到的粒子节点
			if (snow->getNumChildren() == 0 && snow_particle)
			{
				Log::message("⚠️ 雪节点没有子节点，直接启用snow_particle\n");
				snow_particle->setEnabled(1);
				Log::message("✅ snow_particle已启用: %s, 状态: %d\n", snow_particle->getName(), snow_particle->isEnabled());

				// 设置粒子位置
				snow_particle->setWorldPosition(snow_pos + Vec3(0, 0, 5));
				Log::message("✅ snow_particle位置设置完成\n");
			}
		}
		else
		{
			Log::message("❌ 雪节点无效，无法启用雪天效果\n");
		}
		Log::message("========== 雪天效果设置完成 ==========\n");
	}
	else if (extern_SetWorldMod == 2)
		{
		Log::message("经典科目模式：跳过晴天渲染配置，等待 Classic_subjects() 设置\n");
		
		}
	else
		{
		Log::message("⚠️ 未选择天气效果，默认加载晴天\n");
		render->loadSettings("worldrender/ceshi.render");
		}
	Log::message("========== weather_init 结束 ==========\n");

	//????
	if (Wu == 3)
	{
		render->setEnvironmentHazeMode(1);
		fog->setHazeMaxDistance(10000);

		if (extern_Target_distance >= 0 && extern_Target_distance > 400)
		{
			//world_fog4->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 0, 400));
			world_fog4->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 1, 1));
			world_fog4->setEnabled(1);
		}
		else if (extern_Target_distance >= 400 && extern_Target_distance > 700)
		{
			world_fog3->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 0, 400));
			world_fog3->setEnabled(1);
		}
		else if (extern_Target_distance >= 700 && extern_Target_distance > 1000)
		{
			world_fog2->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 0, 400));
			world_fog2->setEnabled(1);
		}
		else if (extern_Target_distance >= 1000 && extern_Target_distance > 1500)
		{
			world_fog1->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 0, 400));
			world_fog1->setEnabled(1);
		}
		else if (extern_Target_distance >= 1500 && extern_Target_distance > 2500)
		{
			world_fog->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 0, 400));
			world_fog->setEnabled(1);
		}

		//world_fog->setEnabled(1);
	}
}

//void Gui_setting::weather_init(int weather, int target_type, int Wu)
//{
//	render = Render::get();
//	Log::message("========== weather_init 开始 ==========\n");
//	Log::message("天气参数: weather=%d, target_type=%d, Wu=%d\n", weather, target_type, Wu);
//
//
//	//0晴天 1雨天 2雪天
//	//天气组为父节点，雨雪为子节点。
//	if (weather == 0)
//	{
//		sunny_node->setEnabled(1);
//		Log::message("? 晴天模式已启用\n");
//		//		render->loadSettings("worldrender/ceshi.render");
//	}
//	else if (weather == 1)
//	{
//		Log::message("========== 启用雨天效果 ==========\n");
//		render->loadSettings("worldrender/rain_day.render");
//
//		if (rain)
//		{
//			rain->setEnabled(1);
//			Log::message("? 雨节点已启用\n");
//
//			//09号镜头上系的粒子效果  粒子为子节点
//			if (rain_particle)
//			{
//				rain_particle->setEnabled(0);  // 先禁用
//				rain_particle->setParent(lanjian07);
//				rain_particle->setPosition(Vec3(0, 0, 5));
//				rain_particle->setEnabled(1);  // 重新启用
//				Log::message("? 雨粒子已启用\n");
//			}
//			else
//			{
//				Log::message("? 雨粒子节点无效\n");
//			}
//
//			//09号机上系的贴花  贴花为子节点
//			if (rain_decal)
//			{
//				rain_decal->setParent(lanjian07);
//				rain_decal->setPosition(Vec3(0, 0, 5));
//				rain_decal->setEnabled(1);
//				Log::message("? 雨贴花已启用\n");
//			}
//			else
//			{
//				Log::message("? 雨贴花节点无效\n");
//			}
//
//			//全局雨滴
//			if (rain_decal_Global && rain_decal_Global1)
//			{
//				rain_decal_Global->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0.0f, 0.0f, 75));
//				rain_decal_Global1->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0.0f, 0.0f, 100));
//				rain_decal_Global->setEnabled(1);
//				rain_decal_Global1->setEnabled(1);
//				Log::message("? 全局雨滴已启用\n");
//			}
//			else
//			{
//				Log::message("? 全局雨滴节点无效\n");
//			}
//		}
//		else
//		{
//			Log::message("? 雨节点无效，无法启用雨天效果\n");
//		}
//		Log::message("========== 雨天效果设置完成 ==========\n");
//	}
//	else if (weather == 2)
//	{
//		Log::message("========== 启用雪天效果 ==========\n");
//		render->loadSettings("worldrender/rain_day.render");
//
//		if (snow)
//		{
//			snow->setEnabled(1);
//			Log::message("? 雪节点已启用\n");
//
//			if (snow_particle)
//			{
//				snow_particle->setEnabled(0);  // 先禁用
//				snow_particle->setParent(lanjian07);
//				snow_particle->setPosition(Vec3(0, 0, 7));
//				snow_particle->setEnabled(1);  // 重新启用
//				Log::message("? 雪粒子已启用\n");
//			}
//			else
//			{
//				Log::message("? 雪粒子节点无效\n");
//			}
//		}
//		else
//		{
//			Log::message("? 雪节点无效，无法启用雪天效果\n");
//		}
//		Log::message("========== 雪天效果设置完成 ==========\n");
//	}
//	else
//	{
//		Log::message("?? 未选择天气效果，默认加载晴天\n");
//		render->loadSettings("worldrender/ceshi.render");
//	}
//	Log::message("========== weather_init 结束 ==========\n");
//
//	//????
//	if (Wu == 3)
//	{
//		render->setEnvironmentHazeMode(1);
//		fog->setHazeMaxDistance(10000);
//
//		if (extern_Target_distance >= 0 && extern_Target_distance > 400)
//		{
//			//world_fog4->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 0, 400));
//			world_fog4->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 1, 1));
//			world_fog4->setEnabled(1);
//		}
//		else if (extern_Target_distance >= 400 && extern_Target_distance > 700)
//		{
//			world_fog3->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 0, 400));
//			world_fog3->setEnabled(1);
//		}
//		else if (extern_Target_distance >= 700 && extern_Target_distance > 1000)
//		{
//			world_fog2->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 0, 400));
//			world_fog2->setEnabled(1);
//		}
//		else if (extern_Target_distance >= 1000 && extern_Target_distance > 1200)
//		{
//			world_fog1->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 0, 400));
//			world_fog1->setEnabled(1);
//		}
//		else
//		{
//			world_fog->setWorldPosition(lanjian07->getWorldPosition() + Vec3(0, 0, 400));
//			world_fog->setEnabled(1);
//		}
//
//	}
//	else
//	{
//		render->setEnvironmentHazeMode(0);
//	}
//
//	//???????? ???????κ???? ????????
//	if (extern_Firing_mode == 1)
//	{
//		render->loadSettings("worldrender/default.render");
//		sunny_node->setEnabled(0);
//	}
//}

void Gui_setting::terrian_init(int terrian_flag)
{
	//0=草原， 1=雪地， 2=沙漠，3=山地
	if (terrian)
	{
		World::get()->removeNode(terrian);
		terrian.clear();
	}

	if (terrian_flag == 0)
	{
		terrian = World::get()->loadNode("landrect/Landscape_plain.node");

	}
	else if (terrian_flag == 1)
	{
		terrian = World::get()->loadNode("landrect/Landscape_ice.node");
	}
	else if (terrian_flag == 2)
	{
		terrian = World::get()->loadNode("landrect/Landscape_deser.node");
	}
	else if (terrian_flag == 3)
	{
		terrian = World::get()->loadNode("landrect/Landscape_mountain.node");
	}
	else
	{
		Log::message("δ?????Σ???????????");
		terrian = World::get()->loadNode("landrect/Landscape_plain.node");
	}


	//?????????????????
	terrian->setEnabled(1);
	terrian->setName("run_terrain");
	terrian->setWorldPosition(Vec3(0, 0, 0));
	terrain_data = ObjectTerrainGlobal::cast(terrian);

	/*WorldBoundBox box_lanjian = lanjian07->getWorldBoundBox();
	double z_lianjian = (box_lanjian.getMax().z - box_lanjian.getMin().z) / 2;
	lanjian07->setWorldPosition(getChildNodeRecursively(terrian, "09")->getWorldPosition() + Vec3(0.0f, 0.0f, 0.4));


	Vec3 pos1 = getChildNodeRecursively(terrian, "09")->getWorldPosition();
	Vec3 pos = lanjian07->getWorldPosition();*/
	lanjian07->setEnabled(1);
}

void Gui_setting::time_init(int firing_mode, int Wendu)
{
	//0????? 1????
	if (firing_mode == 0)
	{
		lanjian07_jingtou_les->setPostMaterials("");
	}
	else if (firing_mode == 1)
	{
		//??????????Σ?????????????????Ч??

		//??????? ???????????? ??????????
		//?????ò????????

		if (extern_Terrain == 0 || extern_Terrain == 3)
		{
			moon_plan_moution->setEnabled(1);
			night_plan_mountion_cloud->setEnabled(1);
			lanjian07_jingtou_les->setPostMaterials("post_sensor_white_2");

		}
		else if (extern_Terrain == 1)
		{
			night_ice_des_cluod->setEnabled(1);
			moon_ice->setEnabled(1);
			lanjian07_jingtou_les->setPostMaterials("post_sensor_white_1");
		}
		else
		{
			night_ice_des_cluod->setEnabled(1);
			moon_Desert->setEnabled(1);
			lanjian07_jingtou_les->setPostMaterials("post_sensor_white_1");
		}


		//		sun->setEnabled(0);
		sunny_node->setEnabled(0);
	}
	else
	{
		Log::message("δ?????????????????????");
		//		sun->setEnabled(1);
		//		sunny_node->setEnabled(1);
	}
}

void Gui_setting::Target_type_init(int target_type, int target_distance, float speed)
{
	//????????0??? 1??? 2?? 3????
	//???α???????????÷?????????λ??????????????????????????????4??????

	if (target_type == 0)
	{
		Attack_Target_node->setEnabled(1);
		//??????  ???????  ??????
		tankelizi1 = getChildNodeRecursively(Attack_Target_node, "plain_vfx_tracks");
		tankelizi2 = getChildNodeRecursively(Attack_Target_node, "ice_vfx_tracks_1");
		tankelizi3 = getChildNodeRecursively(Attack_Target_node, "Desert_vfx_tracks_2");

		//???????ο??????????
		if (extern_Terrain == 0)
		{
			tankelizi1->setEnabled(1);
		}
		else if (extern_Terrain == 1)
		{
			tankelizi2->setEnabled(1);
		}
		else if (extern_Terrain == 2)
		{
			tankelizi3->setEnabled(1);
		}
		else
		{
			tankelizi1->setEnabled(1);
		}

		const std::string str1 = "l_wheel_";
		const std::string str2 = "r_wheel_";
		//track_vehicle_instance.init(Attack_Target_node, 12, game->getPlayer(), speed, str1, str2, str1, str2);

		ceshidian1 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian1");
		ceshidian2 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2");
		ceshidian2_1 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2_1");
		ceshidian2_2 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2_2");
		//??????? ??????????????α?????
	}
	else if (target_type == 1)
	{
		tankelizi1 = getChildNodeRecursively(Attack_Target_node, "plain_vfx_tracks_1");
		tankelizi2 = getChildNodeRecursively(Attack_Target_node, "ice_vfx_tracks_2");
		tankelizi3 = getChildNodeRecursively(Attack_Target_node, "Desert_vfx_tracks_1");
		//???????ο??????????
		if (extern_Terrain == 0)
		{
			tankelizi1->setEnabled(1);
		}
		else if (extern_Terrain == 1)
		{
			tankelizi2->setEnabled(1);
		}
		else if (extern_Terrain == 2)
		{
			tankelizi3->setEnabled(1);
		}
		else
		{
			tankelizi1->setEnabled(1);
		}

		const std::string str1 = "M1A1_Load wheel_L_";
		const std::string str2 = "M1A1_Load wheel_R_";
		//track_vehicle_instance.init(Attack_Target_node, 14, game->getPlayer(), speed, str1, str2, str1, str2);

		ceshidian1 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian1");
		ceshidian2 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2");
		ceshidian2_1 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2_1");
		ceshidian2_2 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2_2");
	}
	else if (target_type == 2)
	{
		tankelizi1 = getChildNodeRecursively(Attack_Target_node, "plain_vfx_tracks_1");
		tankelizi2 = getChildNodeRecursively(Attack_Target_node, "ice_vfx_tracks_2");
		tankelizi3 = getChildNodeRecursively(Attack_Target_node, "Desert_vfx_tracks_1");
		//???????ο??????????
		if (extern_Terrain == 0)
		{
			tankelizi1->setEnabled(1);
		}
		else if (extern_Terrain == 1)
		{
			tankelizi2->setEnabled(1);
		}
		else if (extern_Terrain == 2)
		{
			tankelizi3->setEnabled(1);
		}
		else
		{
			tankelizi1->setEnabled(1);
		}

		const std::string str1 = "AQTK_MX_L_";
		const std::string str2 = "AQTK_MX_R_";
		//track_vehicle_instance.init(Attack_Target_node, 14, game->getPlayer(), speed, str1, str2, str1, str2);

		ceshidian1 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian1");
		ceshidian2 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2");
		ceshidian2_1 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2_1");
		ceshidian2_2 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2_2");
	}

	Attack_Target_node->setName("target_one");
	Attack_Target_node->setEnabled(1);

	if (user_type > 0)
	{
		if (Attack_target_node_clone.isEmpty())
		{
			Attack_target_node_clone = Attack_Target_node->clone();
			Attack_target_node_clone->setName("target_two");
			Editor::get()->addNode(Attack_target_node_clone);
		}
		else
		{
			World::get()->removeNode(Attack_target_node_clone);
			Attack_target_node_clone->release();
			Attack_target_node_clone = Attack_Target_node->clone();
			Attack_target_node_clone->setName("target_two");
			Editor::get()->addNode(Attack_target_node_clone);
		}
	}
}

// ???????
float mydot(const Vec3& a, const Vec3& b) {
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

// ???????
Vec3 mycross(const Vec3& a, const Vec3& b) {
	return {
		a.y * b.z - a.z * b.y,
		a.z * b.x - a.x * b.z,
		a.x * b.y - a.y * b.x
	};
}

#define VERTICAL_DISTANCE 10.f

//????????λ??       // ?????? ???????? ??????????????????????????   ? ?????????κ????????
void Gui_setting::firing_position(int terrian_flag, int Battlefield_number, int target_type, float speed)
{
	//????  ???0=???? 1=??? ?? 2=????3=???
	Vec3 pos_07;

	Vec3 normal, v_dir;
	if (target_type > 2)
	{
		speed = 0;
	}

	if (speed > 0) //?????
	{
		if (target_type < 3)
		{//??? 


			switch (terrian_flag)
			{
			case 0://plain		????400???700???1000???1200???1500???1800???2000???2400???2800??
				if (Battlefield_number > 0 && Battlefield_number <= 400)//??????500??
				{
					pos_07 = Vec3(-966, 1161.8 - (400 - Battlefield_number), 152.7);
					pos_target = Vec3(-1206, 1809.5 - (400 - Battlefield_number), 149.7);
					pos_target_right = Vec3(-1100, 1809.5 - (400 - Battlefield_number), 149.7);
					//pos_target_left = Vec3(-1306, 1809.5 - (400 - Battlefield_number), 149.7);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
				}
				else if (Battlefield_number > 400 && Battlefield_number <= 700)
				{
					pos_07 = (Vec3(507.5, -519.4 - (700 - Battlefield_number), 150.0));
					pos_target = (Vec3(301.3, 498.5 - (700 - Battlefield_number), 150));
					pos_target_right = Vec3(818.00, 487.6 - (700 - Battlefield_number), 150);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
				}
				else if (Battlefield_number > 700 && Battlefield_number <= 1000)
				{
					pos_07 = (Vec3(-2000, -2000 - (1000 - Battlefield_number), 154.7));
					pos_target = (Vec3(-350, -1880 - (1000 - Battlefield_number), 154.7));
					pos_target_right = Vec3(-350, -2350 - (1000 - Battlefield_number), 154.7);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
				}
				else if (Battlefield_number > 1000 && Battlefield_number <= 1200)
				{
					pos_07 = (Vec3(723, 1418.8 - (1200 - Battlefield_number), 149.7));
					pos_target = (Vec3(900, -701 - (1200 - Battlefield_number), 149.7));
					pos_target_right = Vec3(400, -701 - (1200 - Battlefield_number), 149.7);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 200;
				}
				else if (Battlefield_number > 1200 && Battlefield_number <= 1500)
				{
					pos_07 = (Vec3(-87, -1000 - (1500 - Battlefield_number), 152));
					pos_target = (Vec3(-2787, -1150 - (1500 - Battlefield_number), 148));
					pos_target_right = Vec3(-2787, -600 - (1500 - Battlefield_number), 148);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 400;
				}
				else if (Battlefield_number > 1500 && Battlefield_number <= 1800)
				{
					pos_07 = (Vec3(-2574.73811, -1841.18746 - (1800 - Battlefield_number), 149));
					pos_target = (Vec3(-836.97130, 1181.25444 - (1800 - Battlefield_number), 158.24267));
					pos_target_right = Vec3(-3083.13280, -1505.32717 - (1800 - Battlefield_number), 149);
					pos_target_right = Vec3(-3083.13280, -1505.32717 - (1800 - Battlefield_number), 149);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 400;
				}
				else if (Battlefield_number > 1800 && Battlefield_number <= 2800)
				{
					pos_07 = (Vec3(-2574.73811, -1841.18746 - (2800 - Battlefield_number), 149));
					pos_target = (Vec3(-836.97130, 1181.25444 - (2800 - Battlefield_number), 158.24267));
					pos_target_right = Vec3(-3083.13280, -1505.32717 - (2800 - Battlefield_number), 149);
					pos_target_right = Vec3(-3083.13280, -1505.32717 - (2800 - Battlefield_number), 149);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 400;
				}

				break;
			case 1:
				//???

				if (Battlefield_number > 0 && Battlefield_number <= 400)
				{
					pos_07 = (Vec3(-1169, 663.7 - (400 - Battlefield_number), 153.0));
					pos_target = (Vec3(-639, 220.9 - (400 - Battlefield_number), 161.7));
					pos_target_right = Vec3(-984.6, -147.3 - (400 - Battlefield_number), 148);

					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
				}
				else if (Battlefield_number > 400 && Battlefield_number <= 700)
				{
					pos_07 = (Vec3(2474.4, -2357 - (700 - Battlefield_number), 154.9));
					pos_target = (Vec3(1797.6, -1516 - (700 - Battlefield_number), 147));
					pos_target_right = Vec3(2295.9, -1468.9 - (700 - Battlefield_number), 149.4);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
				}
				else if (Battlefield_number > 700 && Battlefield_number <= 1000)
				{
					pos_07 = (Vec3(4003.22, 1372.299 - (1000 - Battlefield_number), 162.2));
					pos_target = (Vec3(2173.1, 1132.5 - (1000 - Battlefield_number), 162));
					pos_target_right = Vec3(1948.3, 1581.9 - (1000 - Battlefield_number), 162);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
				}
				else if (Battlefield_number > 1000 && Battlefield_number <= 1200)
				{
					pos_07 = (Vec3(2860, 1412.6 - (1200 - Battlefield_number), 162.5));
					pos_target = (Vec3(185.0, 1156.899 - (1200 - Battlefield_number), 162));
					pos_target_right = Vec3(578.3, 1732.4 - (1200 - Battlefield_number), 162);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 1800;
				}
				else if (Battlefield_number > 1200 && Battlefield_number <= 1500)
				{
					pos_07 = (Vec3(313.6447, -4531.76 - (1500 - Battlefield_number), 155.9));
					pos_target = (Vec3(-2067, -4604.8 - (1500 - Battlefield_number), 153.0));
					pos_target_right = Vec3(-1848.0, -3452.7 - (1500 - Battlefield_number), 152.99);
					normal = pos_target_right - pos_target;

					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 600;
				}
				else if (Battlefield_number > 1500 && Battlefield_number <= 2800)
				{
					pos_07 = (Vec3(-3774.02887, 841.42484 - (2800 - Battlefield_number), 150.0));
					pos_target = (Vec3(-522.93843, 2140.49829 - (2800 - Battlefield_number), 152.23047));
					pos_target_right = Vec3(-354.23434, 1670.67862 - (2800 - Battlefield_number), 162.90763);
					normal = pos_target_right - pos_target;

					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 600;
				}
				break;
			case 2:  //???????
				
				if (Battlefield_number > 0 && Battlefield_number <= 400)
				{
					pos_07 = (Vec3(1000, 8000 - (400 - Battlefield_number), 1015));
					pos_target = (Vec3(1091.5, 7554.8 - (400 - Battlefield_number), 990.6));
					pos_target_right = Vec3(600.7, 7428.5 - (400 - Battlefield_number), 987);
					normal = pos_target_right - pos_target;

					path_dir = normalize(normal);
					path_length = Math::length(normal);
				}
				else if (Battlefield_number > 400 && Battlefield_number <= 700)
				{
					pos_07 = (Vec3(1757.8, 13000 - (700 - Battlefield_number), 990));
					pos_target = (Vec3(1783.3, 14315 - (700 - Battlefield_number), 979));
					pos_target_right = Vec3(2267.9, 14438 - (700 - Battlefield_number), 979);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
				}
				else if (Battlefield_number > 700 && Battlefield_number <= 1000)
				{
					pos_07 = (Vec3(19760, -10355.5 - (1000 - Battlefield_number), 1017));
					pos_target = (Vec3(19738, -11974.5 - (1000 - Battlefield_number), 1010.6));
					pos_target_right = Vec3(19024.3, -12065.3 - (1000 - Battlefield_number), 999);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
				}
				else if (Battlefield_number > 1000 && Battlefield_number <= 1200)
				{
					pos_07 = (Vec3(15380, -7600 - (1200 - Battlefield_number), 1026));
					pos_target = (Vec3(17372.4, -7349.8 - (1200 - Battlefield_number), 999));
					pos_target_right = Vec3(17387, -7849 - (1200 - Battlefield_number), 1008.2);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 200;
				}
				else if (Battlefield_number > 1200 && Battlefield_number <= 1500)
				{
					pos_07 = (Vec3(2400, 6500 - (1500 - Battlefield_number), 1000));
					pos_target = (Vec3(5029.6, 6749 - (1500 - Battlefield_number), 1013));
					pos_target_right = Vec3(4961.4, 6250 - (1500 - Battlefield_number), 1020);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 400;
				}
				else if (Battlefield_number > 1800 && Battlefield_number <= 2800)
				{
					pos_07 = (Vec3(1629.46899, 6275.89227 - (2800 - Battlefield_number), 1022.88109));
					pos_target = (Vec3(-131.21984, 9326.63850 - (2800 - Battlefield_number), 987.48913));
					pos_target_right = Vec3(302.26388, 9576.83636 - (2800 - Battlefield_number), 985.24676);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 100;
				}

				break;
			case 3: //????????
				Battlefield_number > 0 && Battlefield_number <= 400;
				Battlefield_number > 400 && Battlefield_number <= 700;
				Battlefield_number > 700 && Battlefield_number <= 1000;
				Battlefield_number > 1000 && Battlefield_number <= 1200;
				Battlefield_number > 1200 && Battlefield_number <= 1500;
				Battlefield_number > 1500 && Battlefield_number <= 1800;
				Battlefield_number > 1800 && Battlefield_number <= 2800;
				if (Battlefield_number > 0 && Battlefield_number <= 400)
				{
					pos_07 = (Vec3(-2823.5, 873.3 - (400 - Battlefield_number), 1026.3));
					pos_target = (Vec3(-2610.95, 306.5 - (400 - Battlefield_number), 950.6));
					pos_target_right = Vec3(-3078.94, 337.90 - (400 - Battlefield_number), 958.0);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
				}
				else if (Battlefield_number > 400 && Battlefield_number <= 700)
				{
					pos_07 = (Vec3(3436, -1400 - (700 - Battlefield_number), 803));
					pos_target = (Vec3(3589.59994, -2531.39994 - (700 - Battlefield_number), 750.91124));
					pos_target_right = Vec3(3305.862289, -2514.045655 - (700 - Battlefield_number), 708.244385);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
				}
				else if (Battlefield_number > 700 && Battlefield_number <= 1000)
				{
					pos_07 = (Vec3(-564.00298, -232.80806 - (1000 - Battlefield_number), 1051.59155));
					pos_target = (Vec3(-886.50, 1000 - (1000 - Battlefield_number), 901.9));
					pos_target_right = Vec3(-386.50, 1000 - (1000 - Battlefield_number), 910);

					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);

				}
				else if (Battlefield_number > 1000 && Battlefield_number <= 1200)
				{
					pos_07 = (Vec3(-355, 2022 - (1200 - Battlefield_number), 1000));
					pos_target = (Vec3(-147.7, -168.2 - (1200 - Battlefield_number), 947.2));
					pos_target_right = Vec3(-593, -28 - (1200 - Battlefield_number), 991.2);
					normal = pos_target_right - pos_target;
					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 200;
				}
				else if (Battlefield_number > 1200 && Battlefield_number <= 1500)
				{
					pos_07 = (Vec3(-344.7, -800 - (1500 - Battlefield_number), 1012.8));
					pos_target = (Vec3(2174.8, -375.2 - (1500 - Battlefield_number), 814.04));
					pos_target_right = Vec3(2313.2, -1157.9 - (1500 - Battlefield_number), 742.1);
					normal = pos_target_right - pos_target;

					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 400;
				}
				else if (Battlefield_number > 1800 && Battlefield_number <= 2800)
				{
					pos_07 = (Vec3(1695.06656, -2457.53706 - (2800 - Battlefield_number), 825.70212));
					pos_target = (Vec3(1432.56483, 1115.78061 - (2800 - Battlefield_number), 993.41842));
					pos_target_right = Vec3(942.78104, 1059.16693 - (2800 - Battlefield_number), 949.4);
					normal = pos_target_right - pos_target;

					path_dir = normalize(normal);
					path_length = Math::length(normal);
					path_length = path_length + 400;
				}

				break;
			}

			double z = getTerrainHeightAt(terrain_data, pos_07);

			lanjian07->setWorldPosition(Vec3(pos_07.x, pos_07.y, z + 10.8));

			//vec3 temp_target_position_normalize = normalize(lanjian07->getWorldDirection());
			//vec3 temp_target_position_real = temp_target_position_normalize * Battlefield_number;

			//if (std::abs(mydot((Vec3)temp_target_position_real, up)) > 0.9f)
			//{
			//	up = { 1.0f, 0.0f, 0.0f }; // ?????????????ο?
			//}
			//// ???????????????????????
			//Vec3 right = mycross((Vec3)temp_target_position_real, up);
			//Vec3 unitRight = normalize(right);
			//pos_target = (Vec3)temp_target_position_real;
			//pos_target_right = (Vec3)temp_target_position_real + unitRight * VERTICAL_DISTANCE;
			//pos_target_left = (Vec3)temp_target_position_real - unitRight * VERTICAL_DISTANCE;
			////pos_target = Vec3(-1206, 1809.5 - (400 - Battlefield_number), 149.7);
			////pos_target_right = Vec3(-1110, 1809.5 - (400 - Battlefield_number), 149.7);
			////pos_target_left = Vec3(-1306, 1809.5 - (400 - Battlefield_number), 149.7);

			//normal = pos_target_right - pos_target;
			//path_dir = normalize(normal);
			//path_length = Math::length(normal);


			Log::message("distance : %f \n", Battlefield_number);
			Log::message("pos_07 position : (x = %f,y = %f,z = %f) \n", pos_07.x, pos_07.y, pos_07.z);
			Log::message("pos_target position : (x = %f,y = %f,z = %f) \n", pos_target.x, pos_target.y, pos_target.z);
			Log::message("pos_target_right position : (x = %f,y = %f,z = %f) \n", pos_target_right.x, pos_target_right.y, pos_target_right.z);
			Log::message("pos_target_left position : (x = %f,y = %f,z = %f) \n", pos_target_left.x, pos_target_left.y, pos_target_left.z);

			Attack_Target_node->setWorldPosition(Vec3(pos_target.x, pos_target.y,getTerrainHeightAt(terrain_data, pos_target)));
			//Attack_Target_node->setWorldPosition(pos_target);
			if (user_type > 0)
			{
				vec3 dir = Attack_Target_node->getWorldDirection(Math::AXIS_NY);
				Vec3 pos = Attack_Target_node->getWorldPosition() + (Vec3)(dir * 50);
				Attack_target_node_clone->setWorldDirection(dir, vec3::UP, Math::AXIS_NY);
				Attack_target_node_clone->setWorldPosition(pos);
			}
			if (extern_move_dir == 1)
			{
				path_dir = Math::normalize(pos_07 - pos_target);
			}
			else if (extern_target_xiexiang == 1)
			{
				path_length = length(pos_07 - pos_target);
				float angle = UNIGINE_DEG2RAD * (rand() % 360);
				Vec3 pos = pos_target + Vec3(path_length * Math::sin(angle), path_length * Math::cos(angle), 0.0);
				pos.z = getTerrainHeightAt(terrain_data, pos);
				path_dir = Math::normalize(pos - pos_target);
			}

			path_init_dir = path_dir;


		}
		


	}
	else if (speed == 0)//????????  
	{

		switch (terrian_flag)
		{

		case 0:  // ???????

			switch (Battlefield_number)
			{

			case 0:
				/*	target_fixed_pos[0] = -966.0;
					target_fixed_pos[1] = -1161.8;
					target_fixed_pos[2] = 152.7;*/

				pos_07 = (Vec3(-966, 1161.8, 152.7));
				pos_target = (Vec3(-868, 1809.5, 148.7));

				break;
			case 1:
				pos_07 = (Vec3(710, -1000, 160));
				pos_target = (Vec3(1800, -1401.20, 148.80));
				break;
			case 2:
				pos_07 = (Vec3(-2000, -2000, 156.7));
				pos_target = (Vec3(-350, -2028, 153.7));
				break;
			case 3:
				pos_07 = (Vec3(723, 1418.8, 149.7));
				pos_target = (Vec3(636, -701, 153.7));
				break;
			case 4:
				pos_07 = (Vec3(-87, -1000, 152));
				pos_target = (Vec3(-2787, -1000, 152));
				break;
			case 5:
				pos_07 = (Vec3(-2574.73811, -1841.18746, 149));
				pos_target = (Vec3(-836.97130, 1181.25444, 158.24267));
				break;
			}
			break;
		case 1: //???????

			switch (Battlefield_number)
			{

			case 0:
				pos_07 = (Vec3(-1169, 663.7, 153.0));
				pos_target = (Vec3(-811, 37, 160.5));
				break;
			case 1:
				pos_07 = (Vec3(2474.4, -2357, 149.0));
				pos_target = (Vec3(2048.6, -1491.8, 148.9));
				break;
			case 2:
				pos_07 = (Vec3(4003.22, 1372.299, 162.2));
				pos_target = (Vec3(2054.7, 1369.8, 162.8));
				break;
			case 3:
				pos_07 = (Vec3(2860, 1412.6, 162.5));
				pos_target = (Vec3(258.4, 1218, 162.5));
				break;
			case 4:
				pos_07 = (Vec3(-250.2, -2328.7, 155.0));
				pos_target = (Vec3(-2693.45, -2783.2, 150.0));
				break;
			case 5:
				pos_07 = (Vec3(-3774.02887, 841.42484, 150.0));
				pos_target = (Vec3(-522.93843, 2140.49829, 152.23047));
				break;
			}

			break;
		case 2:  //???????
			switch (Battlefield_number)
			{

			case 0:
				pos_07 = (Vec3(1000, 8000, 1015));
				pos_target = (Vec3(854.2, 7503.3, 991.85));
				break;
			case 1:
				pos_07 = (Vec3(1757.8, 13000, 980));
				pos_target = (Vec3(2026, 14376.7, 979.0));
				break;
			case 2:
				pos_07 = (Vec3(19760, -10355.5, 1017));
				pos_target = (Vec3(19492, -12015.8, 1023.41083));
				break;
			case 3:
				pos_07 = (Vec3(15380, -7600, 1026));
				pos_target = (Vec3(17380, -7600, 1008));
				break;
			case 4:
				pos_07 = (Vec3(2400, 6500, 1000));
				pos_target = (Vec3(5000, 6500, 1023.5));
				break;
			case 5:
				pos_07 = (Vec3(1629.46899, 6275.89227, 1022.88109));
				pos_target = (Vec3(-131.21984, 9326.63850, 987.48913));
				break;
			}

			break;
		case 3: //???????
			switch (Battlefield_number)
			{
			case 0:
				pos_07 = (Vec3(-2834, -994.69996, 1035.99981));
				pos_target = (Vec3(-2422.50006, -1228.89993, 1047.61370));
				break;
			case 1:
				pos_07 = (Vec3(3436, -1400, 803));
				pos_target = (Vec3(3518.4, -2452.8, 738.2));
				break;
			case 2:
				pos_07 = (Vec3(-564.00298, -232.80806, 1051.59155));
				pos_target = (Vec3(-886.50, 1000, 901.9));
				break;
			case 3:
				pos_07 = (Vec3(-355, 2022, 1000));
				pos_target = (Vec3(-347, 33, 971));
				break;
			case 4:
				pos_07 = (Vec3(-344.7, -800, 1012.8));
				pos_target = (Vec3(2174.8, -375.2, 814.04));
				break;
			case 5:
				pos_07 = (Vec3(1695.06656, -2457.53706, 825.70212));
				pos_target = (Vec3(1432.56483, 1115.78061, 993.41842));
				break;
			}
			break;
		}

		//δ?????? ????

		if (terrian_flag > 4)
		{
			pos_07 = (Vec3(710, -1000, 160));
			pos_target = (Vec3(780, 200, 150.5));
		}

		//??????λ??pos_target ?????????????????λ??
		//??????????????????400???700???1000???1200???1500???1800???2000???2400???2800???

		pos_target = pos_07 + Vec3(0, 1, 0) * Battlefield_number * 0.5;//????????0.5??


		double z = getTerrainHeightAt(terrain_data, pos_07);

		lanjian07->setWorldPosition(Vec3(pos_07.x, pos_07.y, z + 1.8));


		Vec3 tmp_pos = pos_target + Vec3(rand() % 30, rand() % 30, 0.0);
		double z1 = getTerrainHeightAt(terrain_data, tmp_pos);

		if (extern_Target_type < 3)
		{
			if (extern_Target_type == 0)//T90???
				Attack_Target_node->setWorldPosition(Vec3(tmp_pos.x, tmp_pos.y, z1 + 1.0));
			else
				Attack_Target_node->setWorldPosition(Vec3(tmp_pos.x, tmp_pos.y, z1));
		}
		else
		{
			Attack_Target_node->setWorldPosition(Vec3(tmp_pos.x, tmp_pos.y, z1));
		}

		if (user_type > 0)
		{
			vec3 dir = Attack_Target_node->getWorldDirection(Math::AXIS_X);
			Vec3 pos = Attack_Target_node->getWorldPosition() + (Vec3)(dir * 30);
			Attack_target_node_clone->setWorldDirection(Attack_Target_node->getWorldDirection(Math::AXIS_Y), vec3::UP, Math::AXIS_Y);
			Attack_target_node_clone->setWorldPosition(pos);
		}

	} //?????

	if (extern_Wu == 3 && !mass_fog_node->isEnabled())//????????
		//if (!mass_fog_node->isEnabled())//????
	{
		Vec3 pos = pos_07;
		pos.z = getTerrainHeightAt(terrain_data, pos);
		mass_fog_mat->setParameterFloat(1, 0.5);
		//mass_fog_mat->setParameterFloat(1, 0.0);
		mass_fog_mat->setParameterFloat(2, 0.005);
		//mass_fog_mat->setParameterFloat(2, 0.0);
		mass_fog_node->setWorldPosition(pos);
		mass_fog_node->setEnabled(1);
	}
	Attack_Target_node->setEnabled(1);
}

void Gui_setting::target_updata(float speed, float ifps)
{
	if (extern_Target_type < 3)
	{
		if (speed > 0)
		{
			srand(time(NULL));
			speed_ratio = 1.0;
			if (extern_speed_mode == 1)
			{
				if (rand() % 2)
				{
					speed_ratio = 1.0 + 1.0 * rand() / RAND_MAX;
				}
				else
				{
					speed_ratio = 1.0 - 1.0 * rand() / RAND_MAX;
				}
			}
			if (user_type < 1)
			{
				NodePtr fadongjilizi = getChildNodeRecursively(Attack_Target_node, "tank_fadongjiweiyan");
				fadongjilizi->setEnabled(1);
				Attack_Target_node->setWorldDirection((vec3)path_dir, vec3(0, 0, 1), AXIS_Y);

				float Speed = speed;
				//Log::message("Speed=%f,speed_ratio=%f,extern_target_move=%d,\n", Speed, speed_ratio, extern_target_move);
				if (speed > 0)
					extern_target_move = 1;

				Attack_Target_node->setWorldPosition(Attack_Target_node->getWorldPosition() + path_dir * extern_target_move * speed * ifps * speed_ratio);
				double z = getTerrainHeightAt(terrain_data, Attack_Target_node->getWorldPosition());
				//Attack_Target_node->setWorldPosition(Vec3(Attack_Target_node->getWorldPosition().x, Attack_Target_node->getWorldPosition().y, z + 1));
				Vec3 pos_0 = Attack_Target_node->getWorldPosition();
				if (extern_Target_type == 0)
					Attack_Target_node->setWorldPosition(Vec3(pos_0.x, pos_0.y, z + 1.0));
				else
					Attack_Target_node->setWorldPosition(Vec3(pos_0.x, pos_0.y, z));

				double z1 = getTerrainHeightAt(terrain_data, ceshidian1->getWorldPosition());
				double z2 = getTerrainHeightAt(terrain_data, ceshidian2->getWorldPosition());
				double z2_1 = getTerrainHeightAt(terrain_data, ceshidian2_1->getWorldPosition());
				double z2_2 = getTerrainHeightAt(terrain_data, ceshidian2_2->getWorldPosition());

				Vec3 dir_left = normalize(Vec3(ceshidian2->getWorldPosition().x, ceshidian2->getWorldPosition().y, z2) - Vec3(ceshidian1->getWorldPosition().x, ceshidian1->getWorldPosition().y, z1));
				Vec3 dir_up = normalize(Vec3(ceshidian2_2->getWorldPosition().x, ceshidian2_2->getWorldPosition().y, z2_2) - Vec3(ceshidian2_1->getWorldPosition().x, ceshidian2_1->getWorldPosition().y, z2_1));

				Attack_Target_node->setWorldDirection((vec3)dir_left, vec3(0, 0, 1), AXIS_X);
				Attack_Target_node->setWorldDirection((vec3)dir_up, vec3(0, 0, 1), AXIS_Y);


			}
			else
			{
				if (iShoot_result_no == 1)
				{
					NodePtr fadongjilizi1 = getChildNodeRecursively(Attack_target_node_clone, "tank_fadongjiweiyan");
					fadongjilizi1->setEnabled(1);
					Attack_target_node_clone->setWorldDirection((vec3)path_dir, vec3(0, 0, 1), AXIS_Y);
					Attack_target_node_clone->setWorldPosition(Attack_target_node_clone->getWorldPosition() + path_dir * extern_target_move * speed * ifps * speed_ratio);
					double z = getTerrainHeightAt(terrain_data, Attack_target_node_clone->getWorldPosition());
					Attack_target_node_clone->setWorldPosition(Vec3(Attack_target_node_clone->getWorldPosition().x, Attack_target_node_clone->getWorldPosition().y, z + 1));

					double z1 = getTerrainHeightAt(terrain_data, ceshidian1->getWorldPosition());
					double z2 = getTerrainHeightAt(terrain_data, ceshidian2->getWorldPosition());
					double z2_1 = getTerrainHeightAt(terrain_data, ceshidian2_1->getWorldPosition());
					double z2_2 = getTerrainHeightAt(terrain_data, ceshidian2_2->getWorldPosition());

					Vec3 dir_left = normalize(Vec3(ceshidian2->getWorldPosition().x, ceshidian2->getWorldPosition().y, z2) - Vec3(ceshidian1->getWorldPosition().x, ceshidian1->getWorldPosition().y, z1));
					Vec3 dir_up = normalize(Vec3(ceshidian2_2->getWorldPosition().x, ceshidian2_2->getWorldPosition().y, z2_2) - Vec3(ceshidian2_1->getWorldPosition().x, ceshidian2_1->getWorldPosition().y, z2_1));

					Attack_target_node_clone->setWorldDirection((vec3)dir_left, vec3(0, 0, 1), AXIS_X);
					Attack_target_node_clone->setWorldDirection((vec3)dir_up, vec3(0, 0, 1), AXIS_Y);
				}
				else if (iShoot_result_no == 2)
				{
					NodePtr fadongjilizi = getChildNodeRecursively(Attack_Target_node, "tank_fadongjiweiyan");
					fadongjilizi->setEnabled(1);
					Attack_Target_node->setWorldDirection((vec3)path_dir, vec3(0, 0, 1), AXIS_Y);
					Attack_Target_node->setWorldPosition(Attack_Target_node->getWorldPosition() + path_dir * extern_target_move * speed * ifps * speed_ratio);
					double z = getTerrainHeightAt(terrain_data, Attack_Target_node->getWorldPosition());
					Attack_Target_node->setWorldPosition(Vec3(Attack_Target_node->getWorldPosition().x, Attack_Target_node->getWorldPosition().y, z + 1));

					double z1 = getTerrainHeightAt(terrain_data, ceshidian1->getWorldPosition());
					double z2 = getTerrainHeightAt(terrain_data, ceshidian2->getWorldPosition());
					double z2_1 = getTerrainHeightAt(terrain_data, ceshidian2_1->getWorldPosition());
					double z2_2 = getTerrainHeightAt(terrain_data, ceshidian2_2->getWorldPosition());

					Vec3 dir_left = normalize(Vec3(ceshidian2->getWorldPosition().x, ceshidian2->getWorldPosition().y, z2) - Vec3(ceshidian1->getWorldPosition().x, ceshidian1->getWorldPosition().y, z1));
					Vec3 dir_up = normalize(Vec3(ceshidian2_2->getWorldPosition().x, ceshidian2_2->getWorldPosition().y, z2_2) - Vec3(ceshidian2_1->getWorldPosition().x, ceshidian2_1->getWorldPosition().y, z2_1));

					Attack_Target_node->setWorldDirection((vec3)dir_left, vec3(0, 0, 1), AXIS_X);
					Attack_Target_node->setWorldDirection((vec3)dir_up, vec3(0, 0, 1), AXIS_Y);

					NodePtr fadongjilizi1 = getChildNodeRecursively(Attack_target_node_clone, "tank_fadongjiweiyan");
					fadongjilizi1->setEnabled(1);
					vec3 dir = Attack_Target_node->getWorldDirection(Math::AXIS_NY);
					Vec3 pos = Attack_Target_node->getWorldPosition() + (Vec3)(dir * 50);
					Attack_target_node_clone->setWorldDirection(dir, vec3::UP, Math::AXIS_NY);
					Attack_target_node_clone->setWorldPosition(pos);
				}
				else
				{
					NodePtr fadongjilizi = getChildNodeRecursively(Attack_Target_node, "tank_fadongjiweiyan");
					fadongjilizi->setEnabled(1);
					Attack_Target_node->setWorldDirection((vec3)path_dir, vec3(0, 0, 1), AXIS_Y);
					Attack_Target_node->setWorldPosition(Attack_Target_node->getWorldPosition() + path_dir * extern_target_move * speed * ifps * speed_ratio);
					double z = getTerrainHeightAt(terrain_data, Attack_Target_node->getWorldPosition());
					Attack_Target_node->setWorldPosition(Vec3(Attack_Target_node->getWorldPosition().x, Attack_Target_node->getWorldPosition().y, z + 1));

					double z1 = getTerrainHeightAt(terrain_data, ceshidian1->getWorldPosition());
					double z2 = getTerrainHeightAt(terrain_data, ceshidian2->getWorldPosition());
					double z2_1 = getTerrainHeightAt(terrain_data, ceshidian2_1->getWorldPosition());
					double z2_2 = getTerrainHeightAt(terrain_data, ceshidian2_2->getWorldPosition());

					Vec3 dir_left = normalize(Vec3(ceshidian2->getWorldPosition().x, ceshidian2->getWorldPosition().y, z2) - Vec3(ceshidian1->getWorldPosition().x, ceshidian1->getWorldPosition().y, z1));
					Vec3 dir_up = normalize(Vec3(ceshidian2_2->getWorldPosition().x, ceshidian2_2->getWorldPosition().y, z2_2) - Vec3(ceshidian2_1->getWorldPosition().x, ceshidian2_1->getWorldPosition().y, z2_1));

					Attack_Target_node->setWorldDirection((vec3)dir_left, vec3(0, 0, 1), AXIS_X);
					Attack_Target_node->setWorldDirection((vec3)dir_up, vec3(0, 0, 1), AXIS_Y);

					NodePtr fadongjilizi1 = getChildNodeRecursively(Attack_target_node_clone, "tank_fadongjiweiyan");
					fadongjilizi1->setEnabled(1);
					vec3 dir = Attack_Target_node->getWorldDirection(Math::AXIS_NY);
					Vec3 pos = Attack_Target_node->getWorldPosition() + (Vec3)(dir * 50);
					Attack_target_node_clone->setWorldDirection(dir, vec3::UP, Math::AXIS_NY);
					Attack_target_node_clone->setWorldPosition(pos);
				}
			}
		}
	}
}

void Gui_setting::jingdian_updata(float ifps)
{
	if (extern_Target_speed == 10)
	{
		NodePtr fadongjilizi = getChildNodeRecursively(Attack_Target_node, "tank_fadongjiweiyan");
		fadongjilizi->setEnabled(1);
		//vec3 tank_dir =   Attack_Target_node->getWorldPosition();
		Attack_Target_node->setWorldDirection((vec3)path_dir, vec3(0, 0, 1), AXIS_Y);
		Attack_Target_node->setWorldPosition(Attack_Target_node->getWorldPosition() + path_dir * extern_target_move * 10 * ifps);
		double z = getTerrainHeightAt(terrain_data, Attack_Target_node->getWorldPosition());
		Attack_Target_node->setWorldPosition(Vec3(Attack_Target_node->getWorldPosition().x, Attack_Target_node->getWorldPosition().y, z + 1));

		double z1 = getTerrainHeightAt(terrain_data, ceshidian1->getWorldPosition());
		double z2 = getTerrainHeightAt(terrain_data, ceshidian2->getWorldPosition());
		double z2_1 = getTerrainHeightAt(terrain_data, ceshidian2_1->getWorldPosition());
		double z2_2 = getTerrainHeightAt(terrain_data, ceshidian2_2->getWorldPosition());

		Vec3 dir_left = normalize(Vec3(ceshidian2->getWorldPosition().x, ceshidian2->getWorldPosition().y, z2) - Vec3(ceshidian1->getWorldPosition().x, ceshidian1->getWorldPosition().y, z1));
		Vec3 dir_up = normalize(Vec3(ceshidian2_2->getWorldPosition().x, ceshidian2_2->getWorldPosition().y, z2_2) - Vec3(ceshidian2_1->getWorldPosition().x, ceshidian2_1->getWorldPosition().y, z2_1));

		Attack_Target_node->setWorldDirection((vec3)dir_left, vec3(0, 0, 1), AXIS_X);
		Attack_Target_node->setWorldDirection((vec3)dir_up, vec3(0, 0, 1), AXIS_Y);
	}
}

//?????  ??? ???  ?? ?????? 3500  ??????? ??? ?????
void Gui_setting::Classic_subjects()
{
	//????????? 2???-2.5???
	Attack_Target_node->setEnabled(1);
	Vec3 pos_07 = (Vec3(723, 1418.8, 149.7));
	Vec3 pos_target = (Vec3(900, -701, 149.7));
	Vec3 pos_target_end = Vec3(400, -701, 149.7);
	Vec3 normal1 = pos_target_end - pos_target;

	path_dir = normalize(normal1);
	path_length = Math::length(normal1);
	path_length = path_length + 200;

	tankelizi1 = getChildNodeRecursively(Attack_Target_node, "plain_vfx_tracks");
	tankelizi1->setEnabled(1);

	ceshidian1 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian1");
	ceshidian2 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2");
	ceshidian2_1 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2_1");
	ceshidian2_2 = getChildNodeRecursively(Attack_Target_node, "dixin_ceshidian2_2");

	lanjian07->setWorldPosition(pos_07);
	Attack_Target_node->setWorldPosition(pos_target);
	Attack_Target_node->setEnabled(1);

	path_init_dir = path_dir;
	//????????Ч??
	tankelizi1 = getChildNodeRecursively(Attack_Target_node, "plain_vfx_tracks");
	tankelizi1->setEnabled(1);

	const std::string str1 = "l_wheel_";
	const std::string str2 = "r_wheel_";
	//track_vehicle_instance.init(Attack_Target_node, 12, game->getPlayer(), 10, str1, str2, str1, str2);

	if (extern_Firing_mode == 0)
	{
		//		sun->setEnabled(1);
		sunny_node->setEnabled(1);
		render->loadSettings("worldrender/ceshi.render");
		lanjian07_jingtou_les->setPostMaterials("");
	}
	else if (extern_Firing_mode == 1)//夜间模式
	{
		//夜间模式：先加载渲染配置
		render->loadSettings("worldrender/default.render");

		//禁用太阳，启用月光和夜间云层
		sunny_node->setEnabled(0);
		sun_node->setEnabled(0);  // 🔧 关键修复：禁用太阳本体

		moon_plan_moution->setEnabled(1);
		moon_node->setEnabled(1);  // 🔧 关键修复：启用月亮
		night_plan_mountion_cloud->setEnabled(1);
		
		//设置太阳月亮系统旋转到夜间位置（0点）
		if (sun_moon)
		{
			sun_moon->setWorldRotation(Math::quat(Math::vec3(0.0f, 1.0f, 0.0f), 180.0f));
			Log::message("太阳/月亮系统已旋转到夜间位置\n");
		}

		//设置夜间后处理效果
		lanjian07_jingtou_les->setPostMaterials("post_sensor_white_2");

		Log::message("=== 经典科目：夜间模式已启用 ===\n");
		Log::message("extern_Firing_mode = %d (夜间)\n", extern_Firing_mode);
	}
}

double Gui_setting::getTerrainHeightAt(ObjectTerrainGlobalPtr terrainPtr, Vec3 player_position)
{
	// auxiliary variables to store topology data
	Vec3 t_point;
	vec3 normal;
	vec3 up;

	// getting local position of the player
	vec4 local_position = vec4(terrainPtr->getIWorldTransform() * Vec4(player_position, 1.0f));

	// fetching topology data for the point that corresponds to player's position
	terrainPtr->fetchTopologyData(local_position.x, local_position.y, t_point, normal, up, 1);

	// returning terrain height at player's position
	return t_point.z;

}

void Gui_setting::update(float ifps, float move, int target_type, float speed, float wu_para1, float wu_para2)
{
	// 🌧️ 雨天模式：持续更新雨滴粒子系统位置跟随摄像机
	if (extern_Weather == 1 && particles_rain_system && lanjian07_jingtou_les)
	{
		Vec3 camera_pos = lanjian07_jingtou_les->getWorldPosition();
		Vec3 particle_pos = Vec3(camera_pos.x, camera_pos.y, camera_pos.z + 5);
		particles_rain_system->setWorldPosition(particle_pos);
	}
	// ❄️ 雪天模式：持续更新雪粒子系统位置跟随摄像机
	if (extern_Weather == 2 && snow_particle && lanjian07_jingtou_les)
	{
		Vec3 camera_pos = lanjian07_jingtou_les->getWorldPosition();
		Vec3 snow_pos = Vec3(camera_pos.x, camera_pos.y, camera_pos.z + 5);   //+50 一会没雪
		snow_particle->setWorldPosition(snow_pos);
	}

	if (Input::get()->isKeyDown('f'))
	{
		ex_bTargetMove = 1;
	}
	//???????????????
	if (speed > 0)
	{
		//·????????????
		if (extern_attack_dir == 1)
		{
			path_dir = path_init_dir;
		}

		//🔧 修复：增加目标单方向移动时间，从原来的0.5改为2.0，使目标移动更	更容易瞄准

		ex_fTargetMoveTime = (path_length / speed) * 2.0;

		//???·?? / ???  ???????????л?
		//if (tank_restart_time + path_length / speed > Game::get()->getTime())
		if (tank_restart_time + ex_fTargetMoveTime > Game::get()->getTime())
		{

		}
		else
		{

			extern_attack_dir = 0;

			path_dir = -path_dir;

			tank_restart_time = Game::get()->getTime();
		}

	}

	//???????
	if (extern_SetWorldMod == 1)
	{
		if (ex_bTargetMove == 1)
		{
			target_updata(speed, ifps);

		}

		new_train_time = extern_train_time;//????????????
		if (new_train_time != old_train_time) {
			sun_moon->setWorldRotation(Math::quat(Math::vec3(0.0f, 1.0f, 0.0f), 180 - extern_train_time * 3.6));
			old_train_time = new_train_time;
		}

		//????????
		wu_para1_new = wu_para1;
		wu_para2_new = wu_para2;
		if (wu_para1_new != wu_para1_old || wu_para2_new != wu_para2_old) {
			mass_fog_mat->setParameterFloat(1, wu_para1);
			mass_fog_mat->setParameterFloat(2, wu_para2);//?????????????????

			wu_para1_old = wu_para1_new;
			wu_para2_old = wu_para2_new;
		}
	}

	//??????
	if (extern_SetWorldMod == 2)
	{
		jingdian_updata(ifps);
	}
	//????????????update??????????
	/*if (target_type < 3)
	{
		if (extern_target_move == 1)
		{
			if(speed > 0)
			{
				track_vehicle_instance.update(ifps, move);
			}
		}
	}*/
}
//??????
void Gui_setting::WingManMove()
{

}

void Gui_setting::flush(int target_type)
{
	//????????????????????
	if (target_type < 3)
	{
		track_vehicle_instance.flush();
	}
}

void Gui_setting::shutdown()
{
	//delete tankptr;
	//delete armored_car;
}

// 停止天气音效(雨、雪等)
void Gui_setting::stopWeatherSounds()
{
	Log::message("========== stopWeatherSounds: 停止所有天气音效 ==========\n");

	// 停止雨天音效
	if (rain && rain->isEnabled())
	{
		Log::message("停止雨天音效\n");
		// 遍历雨节点的所有子节点,找到并停止所有SoundSource
		for (int i = 0; i < rain->getNumChildren(); i++)
		{
			NodePtr child = rain->getChild(i);
			if (child->getType() == Node::SOUND_SOURCE)
			{
				SoundSourcePtr sound_source = SoundSource::cast(child);
				if (sound_source)
				{
					sound_source->stop();
					Log::message("  ✅ 已停止雨天音效: %s\n", sound_source->getName());
				}
			}
		}
		// 禁用雨节点
		rain->setEnabled(0);
		particles_rain_system.clear();
		Log::message("  ✅ 雨天节点已禁用\n");
	}

	// 停止雪天音效
	if (snow && snow->isEnabled())
	{
		Log::message("停止雪天音效\n");
		// 遍历雪节点的所有子节点,找到并停止所有SoundSource
		for (int i = 0; i < snow->getNumChildren(); i++)
		{
			NodePtr child = snow->getChild(i);
			if (child->getType() == Node::SOUND_SOURCE)
			{
				SoundSourcePtr sound_source = SoundSource::cast(child);
				if (sound_source)
				{
					sound_source->stop();
					Log::message("  ✅ 已停止雪天音效: %s\n", sound_source->getName());
				}
			}
		}
		// 禁用雪节点
		snow->setEnabled(0);
		Log::message("  ✅ 雪天节点已禁用\n");
	}

	Log::message("========== stopWeatherSounds: 所有天气音效已停止 ==========\n");
}

void  Gui_setting::Loadtarget()
{

	if (Attack_Target_node.isValid())
	{
		Attack_Target_node->setEnabled(0);
	}

	switch (extern_Target_type)
	{
	case 0:
		Attack_Target_node = editor->getNodeByName("T90");
		break;
	case 1:
		Attack_Target_node = editor->getNodeByName("m1a1");
		break;
	case 2:
		Attack_Target_node = editor->getNodeByName("AQTK");
		break;
	case 3:
		Attack_Target_node = editor->getNodeByName("Bunker_ok");
		break;
	case 4:
		Attack_Target_node = editor->getNodeByName("Anbao");
		break;
	case 5:
		Attack_Target_node = editor->getNodeByName("Diaobao");
		break;
	case 6:
		Attack_Target_node = editor->getNodeByName("Stone");
		break;
	case 7:
		Attack_Target_node = editor->getNodeByName("houses_target");
		break;
	}
	////??????
	//if (target_nodes_vector.size() > 0)
	//{
	//	for (int i = 0; i < target_nodes_vector.size(); i++)
	//	{
	//		target_nodes_vector[i]->setEnabled(0);
	//		World::get()->removeNode(target_nodes_vector[i]);
	//	}
	//	target_nodes_vector.clear();
	//	target_nodes_vector.destroy();
	//}


	////attack_target_node??1?????
	//if (ex_iTargetNum > 0)
	//{
	//	for (int i = 0; i < ex_iTargetNum; i++)
	//	{
	//		NodePtr temp_node = Attack_Target_node->clone();
	//		Vec3 tmppos = Attack_Target_node->getWorldPosition();
	//		tmppos += Vec3(10.0 * (i + 1), 10.0 * (i + 1), 0);
	//		temp_node->setWorldPosition(tmppos);
	//		temp_node->setRotation(Attack_Target_node->getRotation());
	//		temp_node->setEnabled(1);
	//		target_nodes_vector.push_back(temp_node);
	//	}
	//}

}

void Gui_setting::RestoreTargetName()
{
	if (Attack_Target_node)
	{
		switch (extern_Target_type)
		{
		case 0:
			Attack_Target_node->setName("T90");
			break;
		case 1:
			Attack_Target_node->setName("m1a1");
			break;
		case 2:
			Attack_Target_node->setName("AQTK");
			break;
		case 3:
			Attack_Target_node->setName("Bunker_ok");
			break;
		case 4:
			Attack_Target_node->setName("Anbao");
			break;
		case 5:
			Attack_Target_node->setName("Diaobao");
			break;
		case 6:
			Attack_Target_node->setName("Stone");
			break;
		case 7:
			Attack_Target_node->setName("houses_target");
			break;
		}
	}

	if (terrian)
		terrian->setEnabled(0);
}