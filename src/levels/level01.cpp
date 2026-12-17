#include "level01.h"

LevelData createLevel01() {
    LevelData level{
        Vector3(0.0f, 1.0f, 10.0f),
        {},
        {},
        {},
        EndPlatform(
            Vector3(-15.0f, 23.0f, -60.0f),
            Vector3(5.0f, 0.5f, 5.0f)
        )
    };
		
		//Plateformes
		level.platforms.emplace_back(
				Vector3(0.0f, 0.5f, 4.0f),
				Vector3(4.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(0.0f, 2.5f, -2.0f),
				Vector3(4.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(-4.0f, 4.5f, -10.0f),
				Vector3(4.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(4.0f, 6.5f, -18.0f),
				Vector3(2.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(0.0f, 7.5f, -28.0f),
				Vector3(4.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(12.0f, 8.0f, -32.0f),
				Vector3(4.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(20.0f, 10.0f, -32.0f),
				Vector3(4.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(30.0f, 12.0f, -32.0f),
				Vector3(4.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(40.0f, 14.0f, -40.0f),
				Vector3(4.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(50.0f, 16.0f, -30.0f),
				Vector3(3.0f, 1.0f, 3.0f)
		);

		level.platforms.emplace_back(
				Vector3(45.0f, 16.5f, -20.0f),
				Vector3(4.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(35.0f, 17.0f, -20.0f),
				Vector3(3.5f, 1.0f, 3.5f)
		);

		level.platforms.emplace_back(
				Vector3(25.0f, 19.0f, -13.0f),
				Vector3(3.0f, 1.0f, 3.0f)
		);

		level.platforms.emplace_back(
				Vector3(15.0f, 20.0f, -25.0f),
				Vector3(2.0f, 1.0f, 3.0f)
		);

		level.platforms.emplace_back(
				Vector3(5.0f, 20.5f, -13.0f),
				Vector3(4.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(-5.0f, 22.0f, -13.0f),
				Vector3(4.0f, 1.0f, 4.0f)
		);

		level.platforms.emplace_back(
				Vector3(-15.0f, 23.0f, -18.0f),
				Vector3(3.0f, 1.0f, 3.0f)
		);

		level.platforms.emplace_back(
				Vector3(-13.0f, 22.0f, -30.0f),
				Vector3(2.5f, 1.0f, 2.5f)
		);

		level.platforms.emplace_back(
				Vector3(-20.0f, 21.0f, -40.0f),
				Vector3(2.0f, 1.0f, 2.0f)
		);

		level.platforms.emplace_back(
				Vector3(-13.3f, 22.0f, -45.5f),
				Vector3(1.0f, 1.0f, 1.0f)
		);

		// Cibles (id, x, y, z, radius, halfThickness)
		level.targets.emplace_back("Cible_1", -4.0f, 2.5f, -8.0f, 1.0f);
		level.targets.emplace_back("Cible_2", 70.0f, 16.0f, -30.0f, 1.5f);
		level.targets.emplace_back("Cible_3", -30.3f, 22.0f, -25.5f, 1.0f);
		level.targets.emplace_back("Cible_4", -5.0f, 22.0f, 15.0f, 2.0f, 0.3f);
		level.targets.emplace_back("Cible_5", 40.0f, 35.5f, -25.0f, 0.7f, 0.1f);

		// Cannons (x, y, z), direction (dirX, dirY, dirZ), fireRate
		level.cannons.emplace_back(20.0f, 11.0f, -20.0f, 0.0f, 0.0f, -2.0f, 1.0f);
		level.cannons.emplace_back(20.0f, 19.0f, -20.0f, 0.5f, 0.0f, 0.0f, 2.0f);

		level.cannons.emplace_back(-15.0f, 23.75f, -65.2f, 0.0f, 0.0f, 0.50f, 2.0f);
		level.cannons.emplace_back(-13.0f, 23.75f, -65.2f, 0.0f, 0.0f, 0.50f, 2.5f);
		level.cannons.emplace_back(-17.0f, 23.75f, -65.2f, 0.0f, 0.0f, 0.50f, 3.0f);
		return level;
}