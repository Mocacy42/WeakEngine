#include "Model.h"

void Model::LoadModel(const char * path)
{
    _modelPath = std::string(path);
    _meshes.clear();
    // import model.fbx/...
    Assimp::Importer importer;
    const unsigned int postProcessFlags = 
    aiProcess_Triangulate |             // 1. 转三角
    aiProcess_GenSmoothNormals |        // 2. 平滑法线
    aiProcess_CalcTangentSpace |        // 3. 计算切线 (用于法线贴图)
    aiProcess_JoinIdenticalVertices |   // 4. 合并顶点
    aiProcess_FlipUVs |                 // 5. 翻转 UV (修复纹理倒立)
    aiProcess_OptimizeMeshes |          // 6. 优化网格
    aiProcess_SortByPType;              // 7. 按类型排序

    const aiScene * scene = importer.ReadFile(path,postProcessFlags);
    if(scene == nullptr || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || scene->mRootNode == nullptr)
    {
        std::cout<< "Error  Assimp:: " << importer.GetErrorString() << "\n";
        return ;
    }
    ProcessNode(scene->mRootNode, scene);
}
void Model::ProcessNode(aiNode * node, const aiScene * scene)
{
    // calculate transform of current node
    // glm::mat4 trans = aiMatrix4x4ToGlm(&node->mTransformation)* parentTransform;

    for(unsigned int i = 0; i < node->mNumMeshes;++i)
    {
        aiMesh * aimesh = scene->mMeshes[node->mMeshes[i]];
        aiMaterial * aimat = scene->mMaterials[aimesh->mMaterialIndex];
        std::shared_ptr<Mesh> pMesh = std::make_shared<Mesh>( ProcessAiMesh(aimesh, scene));
        std::shared_ptr<Material> pMat = std::make_shared<Material>(); 

        
        Renderer renderer;
        renderer.SetMesh(std::move(pMesh));
    
        _renderer.push_back(renderer);
     
    }
    for (unsigned int i = 0; i < node->mNumChildren; i++) {
        ProcessNode(node->mChildren[i], scene);
    }

}
Mesh Model::ProcessAiMesh(aiMesh * aimesh, const aiScene * scene)
{
    std::vector<Vertex> vertices(aimesh->mNumVertices);
    std::vector<unsigned int> indices;

    for(unsigned int i = 0; i < aimesh->mNumVertices; ++i)
    {
        Vertex vertex;
        // position
        vertex.Position = aiVector3DToGlm( aimesh->mVertices[i]);
        // normal
        if(aimesh->HasNormals())
        {
            vertex.Normal = aiVector3DToGlm(aimesh->mNormals[i]);
        }
        // tangebt bitangent
        if(aimesh->HasTangentsAndBitangents())
        {
            vertex.Tangent = aiVector3DToGlm( aimesh->mTangents[i]);
            vertex.Bitangent = aiVector3DToGlm(aimesh->mBitangents[i]);
        }
        // Color
        if(aimesh->HasVertexColors(0))
        {
            vertex.Color = aiColor4DToGlm(aimesh->mColors[0][i]);
        }
        else
            vertex.Color = glm::vec4(1.f,1.f,1.f,1.f);
        // texcoords
        for (unsigned int j = 0; j < AI_MAX_NUMBER_OF_TEXTURECOORDS; j++) 
        {
            glm::vec2 uv;
            if (aimesh->HasTextureCoords(j)) {
                uv = glm::vec2(
                    aimesh->mTextureCoords[j][i].x,
                    aimesh->mTextureCoords[j][i].y
                );
            } else {
                uv = glm::vec2(0.0f, 0.0f);
            }
            switch (j)
            {
                case 1 : vertex.Texcoord1 = uv; break;
                case 2 : vertex.Texcoord2 = uv; break;
                case 3 : vertex.Texcoord3 = uv; break;
                case 4 : vertex.Texcoord4 = uv; break;
                case 5 : vertex.Texcoord5 = uv; break;
                case 6 : vertex.Texcoord6 = uv; break;
                case 7 : vertex.Texcoord7 = uv; break;
                case 8 : vertex.Texcoord8 = uv; break;
                default:
                case 0 : vertex.Texcoord0 = uv; break;

            }
        }
        vertices.push_back(vertex);
    }
    
    // indices
    for (unsigned int i = 0; i < aimesh->mNumFaces; i++) {
        aiFace face = aimesh->mFaces[i];
        for (unsigned int j = 0; j < face.mNumIndices; j++) {
            indices.push_back(face.mIndices[j]);
        }
    }

    return Mesh(vertices,indices);

}
Material Model::ProcessAiMaterial(aiMaterial * aimat,const aiScene * scene)
{
    Material mat;
    aiString texturePath;
    if(aimat->GetTexture(aiTextureType_DIFFUSE,0,&texturePath) == AI_SUCCESS)
    {
        
        std::shared_ptr<Texture> pTex = std::make_shared<Texture>( texturePath.C_Str());
        mat.SetTexture("_DiffuseColor",std::move( pTex));
    }
    for(unsigned int i = 0; i < aimat->mNumProperties; ++i)
    {
        auto prop =aimat->mProperties[i];

        
      
    }
}