#include "material.h"
#include "shader.h"
#include "root.h"

using namespace std;
using namespace glm;

namespace vb01{
	Material::Material(string shaderName, bool geometryShader){
		shader = new Shader(shaderName);
	}

	Material::~Material(){
		delete shader;
	}

	Material::Uniform* Material::getUniform(string name){
			Uniform *uni = nullptr;

			for(Uniform *u : uniforms)
					if(u->name == name){
							uni = u;
							break;
					}

			return uni;
	}

	void Material::setIntUniform(string name, int value){
		IntUniform *uni = (IntUniform*)getUniform(name);
		uni->value = value;
	}

	void Material::setBoolUniform(string name, bool value){
		BoolUniform *uni = (BoolUniform*)getUniform(name);
		uni->value = value;
	}

	void Material::setFloatUniform(string name, float value){
		FloatUniform *uni = (FloatUniform*)getUniform(name);
		uni->value = value;
	}

	void Material::setTexUniform(string name, Texture *texture, bool animatable){
		TextureUniform *uni = (TextureUniform*)getUniform(name);
		uni->value = texture;
		uni->animatable = animatable;
	}

	void Material::setVec2Uniform(string name, Vector2 value){
		Vector2Uniform *uni = (Vector2Uniform*)getUniform(name);
		uni->value = value;
	}

	void Material::setVec3Uniform(string name, Vector3 value){
		Vector3Uniform *uni = (Vector3Uniform*)getUniform(name);
		uni->value = value;
	}

	void Material::setVec4Uniform(string name, Vector4 value){
		Vector4Uniform *uni = (Vector4Uniform*)getUniform(name);
		uni->value = value;
	}

	void Material::update(){
		shader->use();

		int i = 0;

		for(Uniform *uni : uniforms){
				switch(uni->type){
						case Uniform::INT:{
								IntUniform *u = (IntUniform*)uni;
								shader->setInt(u->value, u->name);
								break;
						}
						case Uniform::BOOL:{
								BoolUniform *u = (BoolUniform*)uni;
								shader->setBool(u->value, u->name);
								break;
						}
						case Uniform::FLOAT:{
								FloatUniform *u = (FloatUniform*)uni;
								shader->setFloat(u->value, u->name);
								break;
						}
						case Uniform::VECTOR_2:{
								Vector2Uniform *u = (Vector2Uniform*)uni;
								shader->setVec2(u->value, u->name);
								break;
						}
						case Uniform::VECTOR_3:{
								Vector3Uniform *u = (Vector3Uniform*)uni;
								shader->setVec3(u->value, u->name);
								break;
						}
						case Uniform::VECTOR_4:{
								Vector4Uniform *u = (Vector4Uniform*)uni;
								shader->setVec4(u->value, u->name);
								break;
						}
						case Uniform::TEXTURE:{
								TextureUniform *u = (TextureUniform*)uni;
								shader->setInt(2 * i, u->name + (u->animatable ? ".pastTexture" : ""));

								if(u->animatable) {
									if(u->value->getNumFrames() > 1){
										shader->setInt(2 * i + 1, u->name + ".nextTexture");
										shader->setFloat(u->value->getMixRatio(), u->name + ".mixRatio");
										shader->setBool(true, u->name + ".animated");
									}
									else
										shader->setBool(false, u->name + ".animated");
								}

								u->value->update(2 * i);

								++i;
								break;
						}
				}

		}
	}

	vector<Material::Uniform*> Material::getUniformsByType(Material::Uniform::Type type){
			vector<Material::Uniform*> uniforms;

			for(Uniform *uni : this->uniforms)
					if(uni->type == type)
							uniforms.push_back(uni);

			return uniforms;
	}

	/// @brief Makes all Vector4Uniforms in the material transparent or opaque
	/// @param transparentValue set to 1 for opaque and the closer a number gets to 0 the more transparent it will be
	/// @param transparent Whether the material is now considered transparent 
	void Material::setAllTransparent(float transparentValue, bool transparent)
	{	
		// For all vector 4's go through and make the w value 0.25 
		for(Uniform *uni : uniforms)
		{
			//Type check the uniform
			if(Vector4Uniform* v4u = dynamic_cast<Vector4Uniform*>(uni))
			{
				v4u->animateComponent4(transparentValue);
			}
			// if(dynamic_cast<Vector4Uniform*>(u) != nullptr)
		}

		setTransparent(transparent);
	}

	/// @brief Sets the Vector4Uniform of the passed name to be transparent or opaque
	/// @param name Name of the Vector4Uniform
	/// @param transparentValue set to 1 for opaque and the closer a number gets to 0 the more transparent it will be
	/// @param transparent  Whether the entire material is now considered transparent 
	void Material::setSpecificTransparent(std::string name, float transparentValue, bool transparent)
	{
		if(Vector4Uniform *uni = (Vector4Uniform*)getUniform(name))
		{
			uni->animateComponent4(transparentValue);
			setTransparent(transparent);
		}
		// Output error message
		std:cerr << "\033[33mWarning:\033[0m Attempted to set transparency on non-Vector4 uniform. Attempt ignored.\n";
	}
}
