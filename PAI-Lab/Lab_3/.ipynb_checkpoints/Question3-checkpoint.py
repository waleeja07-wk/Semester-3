Coupon = "SAVE10"
Cart_Total = 800
is_premium_member = False
match Coupon:
    case "SAVE10":
        discount = Cart_Total * 0.1
    case "SUPER50":
        discount = 50
    case _:
        discount = 0
        print("Invalid coupon code")

Cart_Total_after_discount = Cart_Total - discount
if is_premium_member or Cart_Total_after_discount >= 1000:
    Shipping_Fee = 0
else:
    Shipping_Fee = 100
    
print("Cart Total: ", Cart_Total, "\nDiscount: ", discount, "\nCart Total After Discount: ", Cart_Total_after_discount)
print("Shipping Fee: ", Shipping_Fee)
print("Total Bill: ", Cart_Total_after_discount + Shipping_Fee)
