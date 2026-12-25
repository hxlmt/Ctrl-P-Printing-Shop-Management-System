// Integration tests: real menu/order/payment functions, with console pauses disabled.
#include <iostream>
#include <iomanip>
#include <windows.h>
#include <string>
#include <vector>
#include <cctype>
#include <conio.h>
#include <ctime>
#include <sstream>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <regex>
int testSystem(const char*) { return 0; }
int testGetch() { return 0; }
#define system testSystem
#define _getch testGetch
#define main printingApplicationMain
#include "../code.cpp"
#undef main
#undef _getch
#undef system

void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}
int main(int argc,char** argv) {
    std::string scenario=argc>1?argv[1]:"guest-bank";
    bool cancelled=scenario=="cancel";
    bool insufficient=scenario=="insufficient-stock";
    bool member=scenario=="member-card"||scenario=="large-member-card";
    bool newMember=scenario=="new-member-wallet"||scenario=="large-new-member-wallet";
    bool large=scenario=="large-guest-bank"||scenario=="large-member-card"||scenario=="large-new-member-wallet";
    int quantity=large?400:insufficient?501:100;
    std::string options=large?"2\n2\n2\n3\n2\n":"1\n1\n1\n2\n1\n";
    std::string inputs="1\n1\n"+std::to_string(quantity)+"\n"+options+"N\n8\n";
    if (!insufficient) {
        inputs+="Y\n";
        if(member) inputs+="1\n0123456789\n";
        else if(newMember) inputs+="2\nAudit New Member\n0100000000\n";
        else inputs+="3\nAudit Guest\n0100000000\n";
        inputs+="Y\n";
        if(cancelled) inputs+="4\n";
        else if(member) inputs+="3\n4111111111111111\n12/30\n123\nY\n";
        else if(newMember) inputs+="1\n0100000000\nY\n";
        else inputs+="2\nDEMO-REFERENCE-001\nY\n";
        if(!cancelled) inputs+="Test Delivery Address\n";
    }
    inputs+="11\n";
    std::istringstream input(inputs);
    std::cin.rdbuf(input.rdbuf());
    std::ostringstream captured;
    auto* originalOutput=std::cout.rdbuf(captured.rdbuf());
    int status=printingApplicationMain();
    std::cout.rdbuf(originalOutput);
    const std::string output=captured.str();std::cout<<output;
    require(status==0,"Application failed to exit normally");
    if(cancelled||insufficient) {
        require(OrderHistory.empty(),"Cancelled order entered history");
        require(cartCount==1,"Cancelled cart was lost");
        require(materials[0].stock==500,"Cancelled order changed stock");
    } else {
        require(OrderHistory.size()==1,"Expected exactly one saved order");
        require(cartCount==0,"Paid cart not cleared");
        require(materials[0].stock==500-quantity,"Stock decrement mismatch");
        const double expectedSubtotal=large?212.0:10.0;
        const double discount=(member?0.10:newMember?0.05:0.0)+(large?0.15:0.0);
        const double expected=expectedSubtotal*1.06*(1-discount);
        require(std::abs(currentOrder.totalAmount-expectedSubtotal)<0.000001,"Subtotal mismatch");
        require(std::abs(currentOrder.finalAmount-expected)<0.000001,"Final amount mismatch");
        require(std::abs(OrderHistory[0].finalAmount-expected)<0.000001,"History total mismatch");
        require(currentOrder.deliveryAddress=="Test Delivery Address","Delivery address mismatch");
        require(OrderHistory[0].items[0].quantity==quantity,"Saved quantity mismatch");
        std::string method=member?"Credit/Debit Card":newMember?"Touch 'n Go eWallet":"Online Banking";
        require(OrderHistory[0].paymentMethod==method,"Payment method mismatch");
        std::ostringstream money;money<<std::fixed<<std::setprecision(2)<<expectedSubtotal*1.06*discount;
        std::regex amountPattern("Discount Amount[ \\t]*:[ ]*RM[ ]*([0-9]+\\.[0-9]{2})");
        int matches=0;
        for(std::sregex_iterator it(output.begin(),output.end(),amountPattern),end;it!=end;++it){
            require((*it)[1].str()==money.str(),"Preview/confirmation/receipt discount differs");++matches;
        }
        require(matches==3,"Expected discount breakdown in all three screens");
        require(output.find("Minimum Spend Discount")!=std::string::npos,"Spending discount detail missing");
        std::ostringstream finalMoney;finalMoney<<std::fixed<<std::setprecision(2)<<expected;
        std::regex finalPattern("(?:Final Amount|TOTAL PAYABLE)[ \\t]*:[ ]*RM[ ]*([0-9]+\\.[0-9]{2})");
        int finalMatches=0;
        for(std::sregex_iterator it(output.begin(),output.end(),finalPattern),end;it!=end;++it){
            require((*it)[1].str()==finalMoney.str(),"Final displayed payable amount differs");++finalMatches;
        }
        require(finalMatches==3,"Expected final payable amount in all three screens");
    }
    std::cout<<"\nTEST PASS: "<<scenario<<"\n";
}

