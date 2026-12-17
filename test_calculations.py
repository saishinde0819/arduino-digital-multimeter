def scaled_voltage(adc_count, adc_reference=5.0, adc_max=1023.0, divider_ratio=5.0):
    return adc_count * adc_reference / adc_max * divider_ratio


def resistance_from_node_voltage(node_voltage, supply_voltage=5.0, reference_ohms=10000.0):
    if node_voltage <= 0 or node_voltage >= supply_voltage:
        return None
    return reference_ohms * node_voltage / (supply_voltage - node_voltage)


def test_voltage_scaling():
    assert scaled_voltage(0) == 0
    assert 9.9 < scaled_voltage(409) < 10.1


def test_resistance_calculation():
    result = resistance_from_node_voltage(2.5)
    assert result == 10000.0
