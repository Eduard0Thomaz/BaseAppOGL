#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CPrimitives.h"


class Scene2 : public CSceneBase
{
public:
		Scene2();
		~Scene2();

		virtual void DrawScene(float deltaTime);
        virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		void ResetSimulation();
		void SpawnCube();
		void DrawCube(glm::vec3 pos, glm::vec3 color);

private:

	// Camera
	CCamera* pCamera;

	// Axis
	CGridAxis* pGridAxis;

	// Shader
	CShader* pShader;

	// Textures
	CTextures* pTextures;

	// Timer
	CTimer* pTimer;			

	// Texto
	CText* pText;			

	// Primitivas
	CPrimitives cube, plane;

	// Simulação das pilhas
	static const int NUM_PILES = 5;		// Total de pilhas
	static const int MAX_CUBES = 10;	// Máximo de cubos por pilha

	std::vector<glm::vec3> piles[NUM_PILES];	// Cor de cada cubo (o índice no vetor é a altura do cubo)
	float fLastSpawn;							// Instante (s) em que o último cubo foi gerado

};

