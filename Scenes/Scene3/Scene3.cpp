#include "Scene3.h"


Scene3::Scene3()
{
	// Cria a câmera
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(0.0f, 3.0f, 17.0f));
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
	pShader->LoadShader("Textured", "Scenes/Scene3/Textured.vert", "Scenes/Scene3/Textured.frag");

	// Cria o gerenciador de grid e axis
	pGridAxis = NULL;
	pGridAxis = new CGridAxis(50.0f);

	// Cria o gerenciador de texturas
	pTextures = NULL;
	pTextures = new CTextures();
	pTextures->LoadTextureLinear(0, "Scenes/Textures/CasaAtlas.jpg");
	pTextures->LoadTextureMipMap(1, "Scenes/Textures/CRATE.BMP");
	pTextures->LoadTextureMipMap(2, "Scenes/Textures/grama.bmp");

	// Cria as malhas
	CreateHouse();
	CreateGround();
	CreateCrate();
}

Scene3::~Scene3()
{
	DestroyMesh(houseMesh);
	DestroyMesh(groundMesh);
	DestroyMesh(crateMesh);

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

void Scene3::DrawScene(float deltaTime)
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

	// Renderiza o Chão (grama repetida 15x15 vezes)
	model = glm::mat4(1.0);
	pShader->SetMat4("model", model);

	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(2);
	pShader->SetInt("Texture0", 0);
	pShader->SetFloat("fTileS", 1.0f);
	pShader->SetFloat("fTileT", 1.0f);
	DrawMesh(groundMesh);

	///////////////////////////////////////////////////////////////////////////////

	// Renderiza a Casa (atlas de textura)
	model = glm::mat4(1.0);
	pShader->SetMat4("model", model);

	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(0);
	pShader->SetInt("Texture0", 0);
	DrawMesh(houseMesh);

	///////////////////////////////////////////////////////////////////////////////

	// Renderiza as Caixas (2 embaixo e 1 em cima)
	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(1);
	pShader->SetInt("Texture0", 0);

	model = glm::mat4(1.0);
	model = glm::translate(model, glm::vec3(9.0f, 0.75f, 0.5f));
	model = glm::rotate(model, glm::radians(10.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	model = glm::scale(model, glm::vec3(1.5f, 1.5f, 1.5f));
	pShader->SetMat4("model", model);
	DrawMesh(crateMesh);

	model = glm::mat4(1.0);
	model = glm::translate(model, glm::vec3(9.0f, 0.75f, 2.2f));
	model = glm::rotate(model, glm::radians(-5.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	model = glm::scale(model, glm::vec3(1.5f, 1.5f, 1.5f));
	pShader->SetMat4("model", model);
	DrawMesh(crateMesh);

	model = glm::mat4(1.0);
	model = glm::translate(model, glm::vec3(9.0f, 2.25f, 1.3f));
	model = glm::rotate(model, glm::radians(25.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	model = glm::scale(model, glm::vec3(1.5f, 1.5f, 1.5f));
	pShader->SetMat4("model", model);
	DrawMesh(crateMesh);

	model = glm::mat4(1.0);
	model = glm::translate(model, glm::vec3(12.0f, 1.4f, -1.0f));
	model = glm::rotate(model, glm::radians(25.0f), glm::vec3(0.0f, 1.5f, 0.0f));
	model = glm::scale(model, glm::vec3(2.0f, 2.8f, 1.6f));
	pShader->SetMat4("model", model);
	DrawMesh(crateMesh);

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

	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}


void Scene3::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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


void Scene3::AddQuad(std::vector<float>& v, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d,
					 glm::vec2 ta, glm::vec2 tb, glm::vec2 tc, glm::vec2 td)
{
	// Um quadrilátero = 2 triângulos (a,b,c) e (a,c,d)
	AddTriangle(v, a, b, c, ta, tb, tc);
	AddTriangle(v, a, c, d, ta, tc, td);
}

void Scene3::AddTriangle(std::vector<float>& v, glm::vec3 a, glm::vec3 b, glm::vec3 c,
						 glm::vec2 ta, glm::vec2 tb, glm::vec2 tc)
{
	float data[] =
	{
		a.x, a.y, a.z, ta.s, ta.t,
		b.x, b.y, b.z, tb.s, tb.t,
		c.x, c.y, c.z, tc.s, tc.t
	};
	v.insert(v.end(), data, data + 15);
}

void Scene3::CreateHouse()
{
	std::vector<float> v;

	// Dimensões da casa
	const float L = 6.0f;		// Metade do comprimento (eixo X)
	const float D = 3.0f;		// Metade da profundidade (eixo Z)
	const float H = 4.0f;		// Altura das paredes
	const float R = 6.2f;		// Altura da cumeeira (topo do telhado)
	const float E = 0.6f;		// Beiral (quanto o telhado passa da parede)
	const float RE = H - (R - H) * (E / D);	// Altura do telhado na beirada

	// Regiões do atlas (a textura é carregada com flip, então V=0 é a parte de baixo da imagem)
	// Parede lisa (metade esquerda de baixo)
	glm::vec2 plain[4]  = { glm::vec2(0.0f, 0.0f),  glm::vec2(0.5f, 0.0f),  glm::vec2(0.5f, 0.5f),  glm::vec2(0.0f, 0.5f) };
	// Parede com janela (metade direita de baixo)
	glm::vec2 window[4] = { glm::vec2(0.5f, 0.0f),  glm::vec2(1.0f, 0.0f),  glm::vec2(1.0f, 0.5f),  glm::vec2(0.5f, 0.5f) };
	// Parede com porta (metade esquerda de cima)
	glm::vec2 door[4]   = { glm::vec2(0.0f, 0.5f),  glm::vec2(0.5f, 0.5f),  glm::vec2(0.5f, 1.0f),  glm::vec2(0.0f, 1.0f) };
	// Telhado (metade direita de cima)
	glm::vec2 roof[4]   = { glm::vec2(0.5f, 0.5f),  glm::vec2(1.0f, 0.5f),  glm::vec2(1.0f, 1.0f),  glm::vec2(0.5f, 1.0f) };

	// Parede da frente (+Z): janela na esquerda e porta na direita
	AddQuad(v, glm::vec3(-L, 0, D), glm::vec3(0, 0, D), glm::vec3(0, H, D), glm::vec3(-L, H, D), window[0], window[1], window[2], window[3]);
	AddQuad(v, glm::vec3( 0, 0, D), glm::vec3(L, 0, D), glm::vec3(L, H, D), glm::vec3( 0, H, D), door[0], door[1], door[2], door[3]);

	// Parede de trás (-Z)
	AddQuad(v, glm::vec3(0, 0, -D), glm::vec3(-L, 0, -D), glm::vec3(-L, H, -D), glm::vec3(0, H, -D), plain[0], plain[1], plain[2], plain[3]);
	AddQuad(v, glm::vec3(L, 0, -D), glm::vec3( 0, 0, -D), glm::vec3( 0, H, -D), glm::vec3(L, H, -D), plain[0], plain[1], plain[2], plain[3]);

	// Parede lateral direita (+X) e o triângulo do oitão
	AddQuad(v, glm::vec3(L, 0, D), glm::vec3(L, 0, -D), glm::vec3(L, H, -D), glm::vec3(L, H, D), plain[0], plain[1], plain[2], plain[3]);
	AddTriangle(v, glm::vec3(L, H, D), glm::vec3(L, H, -D), glm::vec3(L, R, 0), glm::vec2(0.0f, 0.25f), glm::vec2(0.5f, 0.25f), glm::vec2(0.25f, 0.5f));

	// Parede lateral esquerda (-X) e o triângulo do oitão
	AddQuad(v, glm::vec3(-L, 0, -D), glm::vec3(-L, 0, D), glm::vec3(-L, H, D), glm::vec3(-L, H, -D), plain[0], plain[1], plain[2], plain[3]);
	AddTriangle(v, glm::vec3(-L, H, -D), glm::vec3(-L, H, D), glm::vec3(-L, R, 0), glm::vec2(0.0f, 0.25f), glm::vec2(0.5f, 0.25f), glm::vec2(0.25f, 0.5f));

	// Telhado: cada água é dividida em 3 pedaços para a textura não ficar esticada
	const int pedacos = 3;
	float larguraTotal = 2.0f * (L + E);
	for (int i = 0; i < pedacos; i++)
	{
		float x0 = -(L + E) + larguraTotal * i / pedacos;
		float x1 = -(L + E) + larguraTotal * (i + 1) / pedacos;

		// Água da frente (+Z)
		AddQuad(v, glm::vec3(x0, RE, D + E), glm::vec3(x1, RE, D + E), glm::vec3(x1, R, 0), glm::vec3(x0, R, 0), roof[0], roof[1], roof[2], roof[3]);

		// Água de trás (-Z)
		AddQuad(v, glm::vec3(x1, RE, -D - E), glm::vec3(x0, RE, -D - E), glm::vec3(x0, R, 0), glm::vec3(x1, R, 0), roof[0], roof[1], roof[2], roof[3]);
	}

	CreateMesh(v, houseMesh);
}

void Scene3::CreateGround()
{
	std::vector<float> v;

	// Plano grande com a textura de grama repetida 15x15 vezes
	AddQuad(v, glm::vec3(-30, 0, 30), glm::vec3(30, 0, 30), glm::vec3(30, 0, -30), glm::vec3(-30, 0, -30),
			glm::vec2(0, 0), glm::vec2(15, 0), glm::vec2(15, 15), glm::vec2(0, 15));

	CreateMesh(v, groundMesh);
}

void Scene3::CreateCrate()
{
	std::vector<float> v;

	glm::vec2 t0(0, 0), t1(1, 0), t2(1, 1), t3(0, 1);

	// Cubo de tamanho 1 centrado na origem (cada face usa a textura inteira)
	// Frente (+Z)
	AddQuad(v, glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3( 0.5f, -0.5f,  0.5f), glm::vec3( 0.5f,  0.5f,  0.5f), glm::vec3(-0.5f,  0.5f,  0.5f), t0, t1, t2, t3);
	// Trás (-Z)
	AddQuad(v, glm::vec3( 0.5f, -0.5f, -0.5f), glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3( 0.5f,  0.5f, -0.5f), t0, t1, t2, t3);
	// Direita (+X)
	AddQuad(v, glm::vec3( 0.5f, -0.5f,  0.5f), glm::vec3( 0.5f, -0.5f, -0.5f), glm::vec3( 0.5f,  0.5f, -0.5f), glm::vec3( 0.5f,  0.5f,  0.5f), t0, t1, t2, t3);
	// Esquerda (-X)
	AddQuad(v, glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3(-0.5f,  0.5f, -0.5f), t0, t1, t2, t3);
	// Topo (+Y)
	AddQuad(v, glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3( 0.5f,  0.5f,  0.5f), glm::vec3( 0.5f,  0.5f, -0.5f), glm::vec3(-0.5f,  0.5f, -0.5f), t0, t1, t2, t3);
	// Base (-Y)
	AddQuad(v, glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3( 0.5f, -0.5f, -0.5f), glm::vec3( 0.5f, -0.5f,  0.5f), glm::vec3(-0.5f, -0.5f,  0.5f), t0, t1, t2, t3);

	CreateMesh(v, crateMesh);
}

void Scene3::CreateMesh(const std::vector<float>& data, MeshGL& mesh)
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

void Scene3::DrawMesh(const MeshGL& mesh)
{
	glBindVertexArray(mesh.VAO);
	glDrawArrays(GL_TRIANGLES, 0, mesh.count);
	glBindVertexArray(0);
}

void Scene3::DestroyMesh(MeshGL& mesh)
{
	glDeleteVertexArrays(1, &mesh.VAO);
	glDeleteBuffers(1, &mesh.VBO);
}
