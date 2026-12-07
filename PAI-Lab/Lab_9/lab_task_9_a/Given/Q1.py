# Lab Task 9 - Question 1 (starter code)
# Complete check_pin(), withdraw() and every TODO below. Do not change the given parts.


# ---------------- GIVEN: do not change ----------------
CORRECT_PIN = "4821"
attempts = ["48a1", "1234", "4821"]   # PINs typed by the customer, in order

balance = 25000
requests = [5000, -200, 12000, 750, "3000", 9000, 2500]   # withdrawal requests, in order


# ---------------- YOUR WORK ----------------
def check_pin(pin):
    """Return True if pin is the correct PIN, False otherwise.
    Raises ValueError if pin is not exactly 4 digits."""
    if pin == CORRECT_PIN:
        return True
    else:
        if len(pin) != 4 or not pin.isdigit():
            raise ValueError("Pin should be exactly 4 digits.")
        return False


def withdraw(balance, amount):
    """Return the new balance after withdrawing amount from balance."""
    # TODO: raise TypeError  if amount is not an int
    if not isinstance(amount, int):
        raise TypeError ("amount should be an int")
        
    #       raise ValueError if amount is 0 or negative
    if amount <= 0:
        raise ValueError("Amount must be greater than 0")
        
    #       raise ValueError if amount is not a multiple of 500
    if (amount % 500) != 0:
        raise ValueError("Amount not a multiple of 500. (ATM has only 500 Rs notes)")
        
    #       raise ValueError if amount is more than the balance
    if amount > balance:
        raise ValueError("Amount is more than the balance")
    #       otherwise return the new balance
    balance -=amount
    return balance


# TODO 1: check the PINs in attempts one by one (at most 3 tries).
#         A PIN that is not 4 digits raises ValueError: print its message.
#         Stop as soon as the PIN is correct. If all 3 tries fail, print "Card blocked".
res = False
for p in attempts[:3]:
    try:
        res = check_pin(p)
        print(res)
    except ValueError as e:
        print(e)
    if res:
        break

# TODO 2: only if the PIN was correct, process the requests one by one.
#         Print the new balance after a successful withdrawal.
#         Handle TypeError and ValueError in separate except blocks, and store each
#         rejected request as a tuple (amount, message) in a list named rejected.
rejected = []
if not res:
    print("Card blocked")
else:
    for r in requests:
        try:
            balance = withdraw(balance, r)
            print(balance)
        except TypeError as t:
            rejected.append((r,str(t)))
            print(t)
        except ValueError as v:
            rejected.append((r,str(v)))
            print(v)

# TODO 3: print the final balance and the rejected list
print(balance)
print(rejected)
