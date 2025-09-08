class TemplateBuild
{
public:
    TemplateBuild() {};
    TemplateBuild(int storeValue) : m_storeValue(storeValue) { };

    TemplateBuild(const TemplateBuild& rhs) 
    {
        this->m_storeValue = rhs.m_storeValue;
    };

    TemplateBuild(TemplateBuild&& rhs) noexcept : m_storeValue(rhs.m_storeValue)
    {
        rhs.m_storeValue = 0;
    };
    

    TemplateBuild& operator=(const TemplateBuild& rhs) 
    {
        if(this != &rhs)
            m_storeValue = rhs.m_storeValue;

        return *this;
    }
    ~TemplateBuild() {};

private:
    int m_storeValue;
};
