#pragma once
#include "Objekat.h"
#include "Kretanje.h"
class Renderer;
enum class TipPlatforme {
	staticna,dinamicna
};

class Platforma : public Objekat {
public:
	Platforma(vec2 poz, vec2 vel);
	Platforma(vec2 poz, vec2 vel, Menadzer* resursi, const std::string& putanjaTeksture);

	Platforma(vec2 poz, vec2 vel, Kretanje kretanje,float brzina, float opseg, int smer,bool resetPoz = false);//dodaj kretanje kao zaseban header
	Platforma(vec2 poz, vec2 vel, Kretanje kretanje, float brzina, float opseg, int smer, Menadzer* resursi, const std::string& putanjaTeksture, bool resetPoz = false); // 11.2026. OBRATITI PAZNJU, DEFAULT VREDNOST MORA NA KRAJ, TO JE RESETPOZ U OVOM SLUCAJU


	void update(float deltaTime) override;
	void render(Renderer& renderer) override;
	void kolizija(Igrac* igrac) override;
	void vrhMerdevina(bool v);
private:
	TipPlatforme tip;
	Kretanje kretanje;
	float brzina;
	float opseg;
	float predjenaDistanca;
	int smer;
	bool jelVrhMerdevina = false;
	bool resetPoz;
	vec2 pocPoz;

};