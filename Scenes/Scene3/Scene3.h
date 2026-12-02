#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CPrimitives.h"


class Scene3 : public CSceneBase
{
public:
		Scene3();
		~Scene3();

		virtual void DrawScene(float deltaTime);
        virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		void AddQuad(std::vector<float>& v, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d,
					 glm::vec2 ta, glm::vec2 tb, glm::vec2 tc, glm::vec2 td);
		void AddTriangle(std::vector<float>& v, glm::vec3 a, glm::vec3 b, glm::vec3 c,
						 glm::vec2 ta, glm::vec2 tb, glm::vec2 tc);

		void CreateHouse();
		void CreateGround();
		void CreateCrate();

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
	MeshGL houseMesh, groundMesh, crateMesh;

};

