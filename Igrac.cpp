#include "Igrac.h"
#include "Renderer.h"
#include "InputHendler.h"
#include "GL/freeglut.h"
#include <iostream>

//staticne i konstantne vrednosti i ako zelim da ih podesim podesicu ih ovde u samoj klasi
const float Igrac::brzinaPenjanja = 80;
const float Igrac::brzinaKretanja = 150;
const float Igrac::gravitacija = 300;

Igrac::Igrac(vec2 poz, vec2 vel):Objekat(poz, vel){
	this->ubrzanje.x = 0.0f;
	this->ubrzanje.y = 0.0f;
	this->pocPozicija = poz;
	this->naZemlji = false;
	this->naMerdevinama = false;
	this->rip = false;
	this->okrenutLevo = false;
}

Igrac::Igrac(vec2 poz, vec2 vel, Menadzer* resursi, const std::string& putanjaTeksture) :Objekat(poz, vel) {
	this->ubrzanje.x = 0.0f;
	this->ubrzanje.y = 0.0f;
	this->pocPozicija = poz;
	this->naZemlji = false;
	this->naMerdevinama = false;
	this->rip = false;
	tekstura = &resursi->getTexture(putanjaTeksture);

}

void Igrac::procesInputa(InputHendler* inputi) {
	//ovo znaci da ce non stop da se prvo stavi ubrzanje na 0, mora tako jer necu klizanje, igrac se zaustavlja u mestu cim nije pritisnuto dugme za kretanje

	
	ubrzanje.x = 0.0f; 
	
	if (inputi->jelSpecDole(GLUT_KEY_LEFT))
		ubrzanje.x = -brzinaKretanja;
	if (inputi->jelSpecDole(GLUT_KEY_RIGHT))
		ubrzanje.x = brzinaKretanja;
	//08.12.
	if (ubrzanje.x < 0.0f) okrenutLevo = true;
	else if (ubrzanje.x > 0.0f) okrenutLevo = false;

	if (naMerdevinama) {
		ubrzanje.y = 0.0f;
		if (inputi->jelSpecDole(GLUT_KEY_UP))
			ubrzanje.y = -brzinaPenjanja;
		if (inputi->jelSpecDole(GLUT_KEY_DOWN))
			ubrzanje.y = brzinaPenjanja;
	}
}

void Igrac::update(float deltaTime) {
	if (!naMerdevinama)
		ubrzanje.y += gravitacija * deltaTime; //gravitacija radi samo ako igrac nije na merdevinama

	poz += ubrzanje * deltaTime;
	

	naMerdevinama = false;
	// ovo sam napisao ovako da ne bih pisao neku logiku sa skidanja sa merdevina
	//tojest , da budem precizniji, smislio sam logiku da kada je igrac zapravo na merdevinama
	//onda se naMerdevinama setuje kao true, lakse je to setovati na false svaki frejm nego pisati posebnu
	//logiku proveravanja da li je na merdevinama ili ne, to ce hendlovati kolizija
}
//reset nivoa, koristice se kad igrac izgubi
void Igrac::reset(vec2 pocPozicija) {
	poz = pocPozicija;
	ubrzanje = vec2(0.0f, 0.0f);
	naZemlji = false;
	naMerdevinama = false;

}

//obicna provera stanja
bool Igrac::jelNaZemlji() const {
	return naZemlji;
}

bool Igrac::jelNaMerdevinama() const {
	return naMerdevinama;
}

//obicni setteri
void Igrac::setNaZemlji(bool v) {
	naZemlji = v;
}

void Igrac::setNaMerdevinama(bool v) {
	naMerdevinama = v;
}

vec2 Igrac::getPocPozicija() {
	return pocPozicija;
}

void Igrac::setPoz(vec2 novaPoz) {
	poz = novaPoz;
}

void Igrac::render(Renderer& renderer){
	Texture& tex = tekstura ? *tekstura : renderer.getUmetnuTeksturu();
	renderer.drawSprite(tex, poz , vel, vec3(0.0f,1.0f,0.0f), okrenutLevo);
}

void Igrac::setUbrzanjeY(float v) {
	ubrzanje.y = v;
}

void Igrac::resetUbrzanje() {
	ubrzanje = vec2(0.0, 0.0);
}

bool Igrac::jelRip() const{
	return rip;
}

void Igrac::resetujRip() {
	rip = false;
}

void Igrac::setRip(bool novRip) {
	rip = novRip;
}

void Igrac::setPocPoz(vec2 novaPocPoz) {
	this->pocPozicija = novaPocPoz;
}