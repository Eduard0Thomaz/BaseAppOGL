#include "Scene2.h"
#include <cstdlib>
#include <ctime>


Scene2::Scene2()
{
	// Cria a câmera
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(0.0f, 5.0f, 18.0f));
	pCamera->MovementSpeed = 100.0f;

	// Cria o Timer
	pTimer = NULL;
	pTimer = new CTimer();
	pTimer->Init();

	// Cria gerenciador de impressão de texto na tela
	pText = NULL;
	pText = new CText();
	pText->InitTextManager();

	// Cria os shaders
	pShader = NULL;
	pShader = new CShader();
	pShader->LoadShader("Grid", "Scenes/Common/grid.vert", "Scenes/Common/grid.frag");
	pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");
	pShader->LoadShader("Cubes", "Scenes/Scene2/Cubes.vert", "Scenes/Scene2/Cubes.frag");

	// Cria o gerenciador de grid e axis
	pGridAxis = NULL;
	pGridAxis = new CGridAxis(15.0f);

	// Cria o gerenciador de texturas
	pTextures = NULL;
	//pTextures = new CTextures();

	// Cria as primitivas (cubos de tamanho 1)
	cube.generateCube(1.0f);
	cube.setupBuffers();

	plane.generatePlane(14.0f, 6.0f);
	plane.setupBuffers();

	// Inicializa o gerador de números aleatórios
	srand((unsigned int)time(NULL));

	fLastSpawn = 0.0f;
	ResetSimulation();
}

Scene2::~Scene2()
{
	cube.cleanup();
	plane.cleanup();

	if (pCamera)
	{
		delete pCamera;
		pCamera = NULL;
	}

	if (pShader)
	{
		delete pShader;
		pShader = NULL;
	}

	if (pGridAxis)
	{
		delete pGridAxis;
		pGridAxis = NULL;
	}

	if (pTextures)
	{
		delete pTextures;
		pTextures = NULL;
	}

	if (pTimer)
	{
		delete pTimer;
		pTimer = NULL;
	}

	if (pText)
	{
		delete pText;
		pText = NULL;
	}
}

void Scene2::DrawScene(float deltaTime)
{
	// Update timer (must be called at start of frame)
	pTimer->Update();

	// Clear the color and depth buffers
	glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Create transformations 
	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (INÍCIO)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	// Gera 1 cubo a cada 1 segundo da simulação
	float tempo = pTimer->GetTime() / 1000.0f;
	if (tempo - fLastSpawn >= 1.0f)
	{
		fLastSpawn = tempo;
		SpawnCube();
	}

	pShader->Use("Cubes");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);

	// Renderiza o Chão
	model = glm::mat4(1.0);
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(0.35, 0.35, 0.4, 1.0));
	plane.render();

	// Renderiza todos os cubos de todas as pilhas
	for (int i = 0; i < NUM_PILES; i++)
	{
		for (int j = 0; j < (int)piles[i].size(); j++)
		{
			// Posição X da pilha e posição Y do cubo (exatamente acima do último)
			glm::vec3 pos = glm::vec3((i - 2) * 1.5f, 0.5f + j, 0.0f);
			DrawCube(pos, piles[i][j]);
		}
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (FIM)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Draw text on the screen (disable depth test and use orthographic projection)
	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));

	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);

	pText->RenderText(std::format("CamPosition\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z), 5.0f, 100.0f, 0.3f);
	pText->RenderText(std::format("CamFoward\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Front.x, pCamera->Front.y, pCamera->Front.z), 5.0f, 80.0f, 0.3f);
	int total = 0;
	for (int i = 0; i < NUM_PILES; i++)
		total += (int)piles[i].size();
	pText->RenderText(std::format("Cubos: {0}/{1}", total, NUM_PILES * MAX_CUBES), 5.0f, 60.0f, 0.3f);

	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}


void Scene2::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
	InputManager& input = InputManager::GetInstance();

	// Camera movement
	if (input.IsKeyPressed(GLFW_KEY_W))
		pCamera->ProcessKeyboard(FORWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_S))
		pCamera->ProcessKeyboard(BACKWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_A))
		pCamera->ProcessKeyboard(LEFT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_D))
		pCamera->ProcessKeyboard(RIGHT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_E))
		pCamera->ProcessKeyboard(UP, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_Q))
		pCamera->ProcessKeyboard(DOWN, deltaTime);

	// Increase/decrease movement speed
	if (input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT))
		pCamera->MovementSpeed = SPEED_MULTIPLIER;
	else
		pCamera->MovementSpeed = SPEED;

	// Process mouse movement
	glm::vec2 mouseDelta = input.GetMouseDelta();
	if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f)
	{
		pCamera->ProcessMouseMovement(mouseDelta.x, mouseDelta.y);
	}

	// Process scroll
	float scrollOffset = input.GetScrollOffset();
	if (scrollOffset != 0.0f)
	{
		pCamera->ProcessMouseScroll(scrollOffset);
	}
}


void Scene2::ResetSimulation()
{
	// Esvazia todas as pilhas
	for (int i = 0; i < NUM_PILES; i++)
		piles[i].clear();
}

void Scene2::SpawnCube()
{
	// Procura as pilhas que ainda possuem espaço
	std::vector<int> freePiles;
	for (int i = 0; i < NUM_PILES; i++)
	{
		if ((int)piles[i].size() < MAX_CUBES)
			freePiles.push_back(i);
	}

	// Todas as pilhas completas: reinicia a simulação
	if (freePiles.empty())
	{
		ResetSimulation();
		return;
	}

	// Sorteia a pilha
	int pile = freePiles[rand() % freePiles.size()];

	// Sorteia a cor (mínimo de 0.2 para não ficar preto)
	glm::vec3 color = glm::vec3(0.2f + 0.8f * (rand() / (float)RAND_MAX),
								0.2f + 0.8f * (rand() / (float)RAND_MAX),
								0.2f + 0.8f * (rand() / (float)RAND_MAX));

	// Insere o novo cubo no topo da pilha
	piles[pile].push_back(color);
}

void Scene2::DrawCube(glm::vec3 pos, glm::vec3 color)
{
	glm::mat4 model = glm::mat4(1.0);
	model = glm::translate(model, pos);
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", glm::vec4(color, 1.0));
	cube.render();
}
