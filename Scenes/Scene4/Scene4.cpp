#include "Scene4.h"
#include <fstream>
#include <sstream>


Scene4::Scene4()
{
	// Cria a câmera
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(8.0f, 6.0f, 26.0f));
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
	pShader->LoadShader("Textured", "Scenes/Scene4/Textured.vert", "Scenes/Scene4/Textured.frag");

	// Cria o gerenciador de grid e axis
	pGridAxis = NULL;
	pGridAxis = new CGridAxis(50.0f);

	// Cria o gerenciador de texturas
	pTextures = NULL;
	pTextures = new CTextures();
	pTextures->LoadTextureMipMap(0, "Scenes/Textures/CasaTex.jpg");
	pTextures->LoadTextureMipMap(1, "Scenes/Textures/grass.bmp");

	// Carrega o objeto do arquivo e cria o chão
	LoadObject("Scenes/Scene4/Casa.txt", houseMesh);
	CreateGround();
}

Scene4::~Scene4()
{
	DestroyMesh(houseMesh);
	DestroyMesh(groundMesh);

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

void Scene4::DrawScene(float deltaTime)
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

	pShader->Use("Textured");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);

	// Renderiza o Chão (grama repetida 25x25 vezes)
	model = glm::mat4(1.0);
	pShader->SetMat4("model", model);

	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(1);
	pShader->SetInt("Texture0", 0);
	pShader->SetFloat("fTileS", 1.0f);
	pShader->SetFloat("fTileT", 1.0f);
	DrawMesh(groundMesh);

	///////////////////////////////////////////////////////////////////////////////

	// Renderiza a Casa carregada do arquivo Casa.txt
	model = glm::mat4(1.0);
	pShader->SetMat4("model", model);

	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(0);
	pShader->SetInt("Texture0", 0);
	DrawMesh(houseMesh);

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
	pText->RenderText(std::format("Casa.txt: {0} vertices ({1} triangulos)", houseMesh.count, houseMesh.count / 3), 5.0f, 60.0f, 0.3f);

	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}


void Scene4::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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


bool Scene4::LoadObject(const char* filename, MeshGL& mesh)
{
	std::ifstream file(filename);
	if (!file.is_open())
	{
		std::cout << "Erro ao abrir o arquivo: " << filename << std::endl;
		return false;
	}

	// Lê todos os números do arquivo.
	// Cada vértice possui 5 números: x, y, z (posição) e s, t (coordenada de textura)
	std::vector<float> data;
	std::string line;
	while (std::getline(file, line))
	{
		// Troca as vírgulas por espaço para o stringstream conseguir separar os números
		for (char& c : line)
		{
			if (c == ',')
				c = ' ';
		}

		std::stringstream ss(line);
		float value;
		while (ss >> value)
			data.push_back(value);
	}
	file.close();

	if (data.size() % 5 != 0)
		std::cout << "Aviso: o arquivo " << filename << " possui numeros sobrando!" << std::endl;

	// Remove sobras para que o total seja múltiplo de 5
	data.resize(data.size() - (data.size() % 5));

	CreateMesh(data, mesh);

	std::cout << "Objeto carregado: " << mesh.count << " vertices" << std::endl;
	return true;
}

void Scene4::CreateGround()
{
	// Plano grande com a textura de grama repetida 25x25 vezes
	float groundData[] =
	{
		// Positions            // Coord. Textura
	   -50.0f,  0.0f,  50.0f,	 0.0f,  0.0f,
		50.0f,  0.0f,  50.0f,	25.0f,  0.0f,
		50.0f,  0.0f, -50.0f,	25.0f, 25.0f,
		50.0f,  0.0f, -50.0f,	25.0f, 25.0f,
	   -50.0f,  0.0f, -50.0f,	 0.0f, 25.0f,
	   -50.0f,  0.0f,  50.0f,	 0.0f,  0.0f
	};

	std::vector<float> v(groundData, groundData + 30);
	CreateMesh(v, groundMesh);
}

void Scene4::CreateMesh(const std::vector<float>& data, MeshGL& mesh)
{
	// Cada vértice possui 5 floats: x, y, z, s, t
	mesh.count = (GLsizei)(data.size() / 5);

	glGenVertexArrays(1, &mesh.VAO);
	glGenBuffers(1, &mesh.VBO);

	glBindVertexArray(mesh.VAO);
	glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
	glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_STATIC_DRAW);

	int stride = 5 * sizeof(float);

	// Atributo 0: Posição
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
	glEnableVertexAttribArray(0);

	// Atributo 1: Coordenada de textura
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);
}

void Scene4::DrawMesh(const MeshGL& mesh)
{
	glBindVertexArray(mesh.VAO);
	glDrawArrays(GL_TRIANGLES, 0, mesh.count);
	glBindVertexArray(0);
}

void Scene4::DestroyMesh(MeshGL& mesh)
{
	glDeleteVertexArrays(1, &mesh.VAO);
	glDeleteBuffers(1, &mesh.VBO);
}
