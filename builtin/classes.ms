class String {
    length;

    func String(str) {
        if (isNull(str))
            return;
        
        length = str.length;

        for (let i = 0; i < str.length; i++) {
            this[i] = str[i];
        }
    }

    func concat(str) {
        for (let i = this.length; i < this.length + str.length; i++) {
            this[i] = str[i - this.length];
        }

        this.length = this.length + str.length;

        this;
    }

    func toString() {
        this;
    }
}