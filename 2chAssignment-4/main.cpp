#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

// PotionRecipe 클래스: 재료 목록을 vector<string>으로 변경
class PotionRecipe {
public:
    std::string potionName;
    std::vector<std::string> ingredients; // 단일 재료에서 재료 '목록'으로 변경

    // 생성자: 재료 목록을 받아 초기화하도록 수정
    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName(name), ingredients(ingredients) {
    }
};

class RecipeManager {
private:
    std::vector<PotionRecipe> recipes;
public:
    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
        recipes.push_back(PotionRecipe(name, ingredients));
    }

    PotionRecipe* findRecipe(const std::string& name) {
        std::vector<PotionRecipe>::iterator it = find_if(recipes.begin(), recipes.end(),
            [name](const PotionRecipe& a) {return a.potionName == name; });
        if (it != recipes.end()) {
            return &(*it);
        }
        else {
            return nullptr;
        }
    }

    std::vector<PotionRecipe> findIngredients(const std::string& name) {
        std::vector<PotionRecipe> results;
        for (const PotionRecipe& p : recipes) {
            if (find(p.ingredients.begin(), p.ingredients.end(), name) != p.ingredients.end()) {
                results.push_back(p);
            }
        }
        return results;
    }
    
    const std::vector<PotionRecipe>& getAllRecipes() const {
        return recipes;
    }

};

class StockManager {
private:
    std::map<std::string, int> potionStack;
public:
    void initializeStock(std::string potionName) {
        potionStack.insert({ potionName, 3 });
    }
    bool dispensePotion(std::string potionName) {
        std::map<std::string, int>::iterator it = potionStack.find(potionName);
        if (it == potionStack.end())return false;
        if (it->second > 0) { 
            it->second--;
            return true;
        }
        else { return false; }
    }
    void returnPotion(std::string potionName) {
        std::map<std::string, int>::iterator it = potionStack.find(potionName);
        if (it == potionStack.end())return;
        if(it->second < 3)
            it->second += 1;
    }
    int getStock(std::string potionName) const{
        const std::map<std::string, int>::const_iterator it = potionStack.find(potionName);
        if (it == potionStack.end())return -1;
        return it->second;
    }
};

// AlchemyWorkshop 클래스: 레시피 목록을 관리
class AlchemyWorkshop {
private:
    RecipeManager recipemanager;
    StockManager stockmanager;
public:
    // addRecipe 메서드: 재료 목록(vector)을 매개변수로 받도록 수정
    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
        recipemanager.addRecipe(name, ingredients);
        stockmanager.initializeStock(name);
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << std::endl;
    }

    // 모든 레시피 출력 메서드
    void displayAllRecipes() const {
        const std::vector<PotionRecipe>& recipes = recipemanager.getAllRecipes();
        if (recipes.empty()) {
            std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
            return;
        }

        std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
        for (size_t i = 0; i < recipes.size(); ++i) {
            std::cout << "- 물약 이름: " << recipes[i].potionName << 
                " 현재 재고: "<< stockmanager.getStock(recipes[i].potionName) << std::endl;
            std::cout << "  > 필요 재료: ";

            // 재료 목록을 순회하며 출력
            for (size_t j = 0; j < recipes[i].ingredients.size(); ++j) {
                std::cout << recipes[i].ingredients[j];
                // 마지막 재료가 아니면 쉼표로 구분
                if (j < recipes[i].ingredients.size() - 1) {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;
        }
        std::cout << "---------------------------\n";
    }

    void findRecipe(const std::string& name){
        PotionRecipe* PR = recipemanager.findRecipe(name);
        std::cout << "---------------------------\n";
        if (PR != nullptr) {
            std::cout << "물약 이름: " << PR->potionName << std::endl;
            std::cout << "  > 필요 재료: ";

            for (size_t j = 0; j < PR->ingredients.size(); ++j) {
                std::cout << PR->ingredients[j];
                if (j < PR->ingredients.size() - 1) {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;
        }
        else {
            std::cout << name + "를 찾지 못했습니다. " << std::endl;
        }
    }
    void findingredients(const std::string& name) {
        for (PotionRecipe p : recipemanager.findIngredients(name)) {
            std::cout << "물약 이름: " << p.potionName << std::endl;
            std::cout << "  > 필요 재료: ";

            for (size_t j = 0; j < p.ingredients.size(); ++j) {
                std::cout << p.ingredients[j];
                if (j < p.ingredients.size() - 1) {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;
        }
    }

    void dispensePotion(std::string potionName) {
        if (stockmanager.dispensePotion(potionName)) {
            std::cout << potionName << "를 지급하였습니다." << std::endl;
            std::cout << "- 물약 이름: " << potionName <<
                " 현재 재고: " << stockmanager.getStock(potionName) << std::endl;
        }
        else
            std::cout << potionName << "는 재고가 없습니다." << std::endl;
        
    }

    void returnPotion(std::string potionName) {
        stockmanager.returnPotion(potionName);
        std::cout<< potionName << "를 돌려받았습니다." << std::endl;
        std::cout << "- 물약 이름: " << potionName <<
            " 현재 재고: " << stockmanager.getStock(potionName) << std::endl;
    }
};

int main() {
    AlchemyWorkshop myWorkshop;

    while (true) {
        std::cout << "연금술 공방 관리 시스템" << std::endl;
        std::cout << "1. 레시피 추가" << std::endl;
        std::cout << "2. 모든 레시피 출력" << std::endl;
        std::cout << "3. 레시피 검색" << std::endl;
        std::cout << "4. 재료 검색" << std::endl;
        std::cout << "5. 물약 제공" << std::endl;
        std::cout << "6. 공병 회수" << std::endl;
        std::cout << "7. 종료" << std::endl;
        std::cout << "선택: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cout << "잘못된 입력입니다. 숫자를 입력해주세요." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            std::string name;
            std::cout << "물약 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            // 여러 재료를 입력받기 위한 로직
            std::vector<std::string> ingredients_input;
            std::string ingredient;
            std::cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << std::endl;

            while (true) {
                std::cout << "재료 입력: ";
                std::getline(std::cin, ingredient);

                // 사용자가 '끝'을 입력하면 재료 입력 종료
                if (ingredient == "끝") {
                    break;
                }
                ingredients_input.push_back(ingredient);
            }

            // 입력받은 재료가 하나 이상 있을 때만 레시피 추가
            if (!ingredients_input.empty()) {
                myWorkshop.addRecipe(name, ingredients_input);
            }
            else {
                std::cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << std::endl;
            }

        }
        
        else if (choice == 2) {
            myWorkshop.displayAllRecipes();
        }

        else if (choice == 3) {
            std::cout << "레시피 검색 : ";
            std::string name;
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);            
            std::cout << "---------------------------\n";
            myWorkshop.findRecipe(name);
            std::cout << "---------------------------\n";
        }
        
        else if (choice == 4) {
            std::cout << "재료 검색 : ";
            std::string name;
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);
            std::cout << "---------------------------\n";
            myWorkshop.findingredients(name);
            std::cout << "---------------------------\n";
        }        
        else if (choice == 5) {
            std::cout << "지급할 포션 : ";
            std::string name;
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);
            std::cout << "---------------------------\n";
            myWorkshop.dispensePotion(name);
            std::cout << "---------------------------\n";
        }
        else if (choice == 6) {
            std::cout << "돌려받을 포션 : ";
            std::string name;
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);
            std::cout << "---------------------------\n";
            myWorkshop.returnPotion(name);
            std::cout << "---------------------------\n";
        }
        else if (choice == 7) {
            std::cout << "공방 문을 닫습니다..." << std::endl;
            break;

        }
        
        else {
            std::cout << "잘못된 선택입니다. 다시 시도하세요." << std::endl;
        }
    }

    return 0;
}