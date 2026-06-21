function calculateAge() {

    let dob = document.getElementById("dob").value;

    //  EMPTY DATE CHECK (UPDATED PLACE)
    if (!dob) {
        document.getElementById("result").innerHTML =
            "Please select your Date of Birth";
        return;
    }

    let birthDate = new Date(dob);
    let today = new Date();

    //  Future date check
    if (birthDate > today) {
        document.getElementById("result").innerHTML =
            "Date of Birth cannot be in future";
        return;
    }

    let years = today.getFullYear() - birthDate.getFullYear();
    let months = today.getMonth() - birthDate.getMonth();
    let days = today.getDate() - birthDate.getDate();

    if (days < 0) {
        months--;
        days += 30;
    }

    if (months < 0) {
        years--;
        months += 12;
    }

    document.getElementById("result").innerHTML =
        `Age: ${years} Years, ${months} Months, ${days} Days`;
}