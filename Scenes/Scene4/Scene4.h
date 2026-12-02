#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CPrimitives.h"


class Scene4 : public CSceneBase
{
public:
		Scene4();
		~Scene4();

		virtual void DrawScene(float deltaTime);
        virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		// Malha simples (posição + coordenada de textura)
		struct MeshGL
		{
			GLuint VAO = 0;
			GLuint VBO = 0;
			GLsizei count = 0;
		};

		void CreateMesh(const std::vector<float>& data, MeshGL& mesh);
		void DrawMesh(const MeshGL& mesh);
		void DestroyMesh(MeshGL& mesh);

		// Loader: lê o arquivo (x,y,z,s,t por vértice) e cria a malha
		bool LoadObject(const char* filename, MeshGL& mesh);
		void CreateGround();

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

	// Malhas
	MeshGL houseMesh, groundMesh;

};

